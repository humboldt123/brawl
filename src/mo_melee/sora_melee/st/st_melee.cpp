#define GR_COLL_DATA_BUILD_FIELDS
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <ft/ft_external_value_accesser.h>
#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <snd/snd_system.h>
#include <so/so_external_value_accesser.h>
#include <so/so_world.h>
#include <st/st_melee.h>
#include <st/st_trigger.h>
#include <types.h>
#include <math.h>
#include <mt/mt_vector.h>
#include <nw4r/math/math_triangular.h>
#include <string.h>
#include <gf/gf_camera.h>
#include <cm/cm_controller_ai.h>

// HYPOTHESIS: an eight-byte tag object of two words; several units build the same two file-local statics (see
// gr/gr_adventure_new_item_box_unk8.h). Not used by the code of this unit.
struct stMeleeUnk8 {
    int m_unk0;
    int m_unk4;
    stMeleeUnk8(int unk0, int unk4) : m_unk0(unk0), m_unk4(unk4) { }
};
static stMeleeUnk8 s_unk8A(0xff, 0);
static stMeleeUnk8 s_unk8B(0xff, 1);

// The listener of the screen fills (the class names come from the RTTI).
class efScreenNotify {
public:
    u8 m_unk0;

    efScreenNotify() : m_unk0(0) { }
    virtual void notify(int state, GXColor* color) = 0;
};

class StageScreenNotify : public efScreenNotify {
public:
    Stage* m_stage;

    virtual void notify(int state, GXColor* color);
};
static StageScreenNotify s_stageScreenNotify;

void stMelee::setPlayerPositionIndexSerial() {
    m_playerPositionIndex[0] = 0;
    m_playerPositionIndex[1] = 1;
    m_playerPositionIndex[2] = 2;
    m_playerPositionIndex[3] = 3;
}

void stMelee::setPlayerPositionIndexFixed(int index) {
    m_playerPositionIndex[0] = index;
    m_playerPositionIndex[1] = index;
    m_playerPositionIndex[2] = index;
    m_playerPositionIndex[3] = index;
}

stMelee::~stMelee() {
    g_soWorld->m_gravityUp = 1.0f;
    g_soWorld->m_gravityDown = 1.0f;
    g_efScreen->m_notify = NULL;
    if (m_wind2ndData != NULL) {
        delete m_wind2ndData;
    }
}

void stMelee::setGravityNormal() {
    g_soWorld->m_gravityUp = 1.0f;
    g_soWorld->m_gravityDown = 1.0f;
}

void stMelee::setGravityHalf() {
    g_soWorld->m_gravityUp = 0.5f;
    g_soWorld->m_gravityDown = 0.5f;
}

float rsqrtf(float);

static inline bool isSmall(float value) {
    double absolute = __fabs(value);
    float magnitude = absolute;
    bool result = false;
    if (magnitude < 0.00001f) {
        result = true;
    }
    return result;
}

// A vector all of whose components are under 0.00001 in size.
static inline bool isNearZero(Vec3f& v) {
    bool result = false;
    if (isSmall(v.m_x) && isSmall(v.m_y) && isSmall(v.m_z)) {
        result = true;
    }
    return result;
}

// HYPOTHESIS: the vector is turned into its length with the reciprocal square root, zero for a vector of nothing.
static inline float vecLength(Vec3f& v) {
    float lengthSq = v.m_z * v.m_z + (v.m_x * v.m_x + v.m_y * v.m_y);
    double absolute = __fabs(lengthSq);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSq * rsqrtf(lengthSq);
}

// Moves a point from "from" towards "to" by the fraction t (limited to 0..1), eased by the kind: 1 follows a sine and 2 a
// cosine over a quarter turn (the keyframes of the Home-Run Contest stage call this by its address).
extern "C" void fn_27_239BDC(stMelee* stage, Vec3f* out, Vec3f* from, Vec3f* to, float t, u8 ease) {
    if (out != NULL && from != NULL && to != NULL) {
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        Vec3f delta;
        delta = *to - *from;
        if (isNearZero(delta) != true) {
            switch (ease) {
            case 1:
                t = nw4r::math::SinIdx(nw4r::math::F32ToU16(t * 16384.0f));
                break;
            case 2:
                t = nw4r::math::CosFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32(nw4r::math::F32ToU16(t * 16384.0f))));
                break;
            }
            float length = vecLength(delta);
            delta.normalize();
            delta.scale(length * t);
        }
        *out = *from + delta;
    }
}

// Builds the collision data of a chain of points laid out 10 units apart along x (one line between each pair of points, the
// last one closing the loop when the work is closed), with a single joint that covers all of it.
void stMelee::initCollData_fromCollWork(grCollData* collData, stCollisionWork* collisionWork, const char* name1,
                                        const char* name2, u16 unk) {
    if (collData != NULL && collisionWork != NULL && collisionWork->m_vtxLen != 0) {
        u16 vtxNum = collisionWork->m_vtxLen;
        float minX, maxX, minY, maxY;
        minX = maxX = minY = maxY = 0.0f;
        u16 lineNum = vtxNum - 1;
        if (collisionWork->m_isClosed == true) {
            lineNum = vtxNum;
        }
        collisionWork->m_vtxDatas = new (Heaps::StageResource) grCollData::VtxData[vtxNum];
        collisionWork->m_lineDatas = new (Heaps::StageResource) grCollData::LineData[lineNum];
        collisionWork->m_jointDatas = new (Heaps::StageResource) grCollData::JointData[1];
        memset(collisionWork->m_vtxDatas, 0, collisionWork->m_vtxLen * sizeof(grCollData::VtxData));
        memset(collisionWork->m_lineDatas, 0, lineNum * sizeof(grCollData::LineData));
        memset(collisionWork->m_jointDatas, 0, sizeof(grCollData::JointData));
        grCollData::VtxData* prev = NULL;
        for (u16 i = 0; i != collisionWork->m_vtxLen; i++) {
            grCollData::VtxData* vtx = &collisionWork->m_vtxDatas[i];
            if (i != 0 && prev != NULL) {
                vtx->m_pos.m_x = prev->m_pos.m_x + 10.0f;
                vtx->m_pos.m_y = prev->m_pos.m_y;
            }
            if (vtx->m_pos.m_x < minX) {
                minX = vtx->m_pos.m_x;
            }
            if (vtx->m_pos.m_x > maxX) {
                maxX = vtx->m_pos.m_x;
            }
            if (vtx->m_pos.m_y < minY) {
                minY = vtx->m_pos.m_y;
            }
            if (vtx->m_pos.m_y > maxY) {
                maxY = vtx->m_pos.m_y;
            }
            prev = vtx;
        }
        for (u16 i = 0; i != lineNum; i++) {
            grCollData::LineData* line = &collisionWork->m_lineDatas[i];
            line->m_pointX = i;
            line->m_pointY = i + 1;
            line->m_prevLine = i - 1;
            line->m_nextLine = i + 1;
            if (i == 0) {
                if (collisionWork->m_isClosed == true) {
                    line->m_prevLine = lineNum - 1;
                } else {
                    line->m_prevLine = -1;
                }
            }
            if (i == lineNum - 1) {
                if (collisionWork->m_isClosed == true) {
                    line->m_pointY = 0;
                    line->m_nextLine = 0;
                } else {
                    line->m_nextLine = -1;
                }
            }
            line->m_unk8 = -1;
            line->m_unkA = -1;
            line->m_flags = 1;
            line->m_kind = unk;
        }
        grCollData::JointData* joint = collisionWork->m_jointDatas;
        joint->m_lineStart = 0;
        joint->m_lineLen = lineNum;
        joint->m_aabBox.m_unk1 = 0.0f;
        joint->m_aabBox.m_unk2 = 0.0f;
        joint->m_aabBox.m_unk3 = 1.0f;
        joint->m_aabBox.m_unk4 = 1.0f;
        joint->m_vtxStart = 0;
        joint->m_vtxLen = collisionWork->m_vtxLen;
        strcpy(joint->m_mdlName, name1);
        strcpy(joint->m_nodeName, name2);
        collData->m_vtxLen = collisionWork->m_vtxLen;
        collData->m_lineLen = lineNum;
        collData->m_jointLen = 1;
        collData->m_unk1 = 0;
        collData->m_vtxDatas = collisionWork->m_vtxDatas;
        collData->m_lineDatas = collisionWork->m_lineDatas;
        collData->m_jointDatas = collisionWork->m_jointDatas;
    }
}

grCollision* stMelee::createCollisionSelf(stCollisionWork* collisionWork, Ground* ground, const char* name1, const char* name2, u16 unk) {
    grCollision* collision;
    if (collisionWork == NULL) {
        return NULL;
    }
    grCollData* collData = new (Heaps::StageResource) grCollData;
    if (collData == NULL) {
        return NULL;
    }
    initCollData_fromCollWork(collData, collisionWork, name1, name2, unk);
    collision = grCollision::create(this, collData, ground, 1);
    setCollision(collision);
    delete collData;
    return collision;
}

// Fills the wind data with the character wind of the stage parameters, blowing over the whole playing field, and starts the
// trigger that watches it. False when the stage has no such wind (or memory runs out).
bool stMelee::createWind2ndOnly() {
    stParam* param = m_stageParam;
    if (param == NULL) {
        return false;
    }
    if (!param->m_characterWindEnabled) {
        return false;
    }
    stPositions* positions = m_stagePositions;
    if (positions == NULL) {
        return false;
    }
    m_wind2ndData = new (Heaps::StageInstance) grGimmickWindData2nd;
    if (m_wind2ndData == NULL) {
        return false;
    }
    Vec3f center;
    Rect2D deadRange;
    if (positions != NULL) {
        positions->getCameraCenter(&center);
        positions->getDeadRange(&deadRange);
    } else {
        center.m_x = 0.0f;
        center.m_y = 0.0f;
        center.m_z = 0.0f;
        deadRange.m_up = 1000.0f;
        deadRange.m_down = -1000.0f;
        deadRange.m_right = -1000.0f;
        deadRange.m_left = 1000.0f;
    }
    memset(m_wind2ndData, 0, sizeof(grGimmickWindData2nd));
    m_wind2ndData->m_pos = center;
    m_wind2ndData->m_speed = param->m_windStrength;
    m_wind2ndData->m_vector = param->m_horizontalWindRotation;
    m_wind2ndData->m_60 = param->m_verticalWindRotation;
    m_wind2ndData->m_64 = param->_216;
    m_wind2ndData->m_68 = param->_220;
    m_wind2ndData->m_72 = param->_224;
    stGimmickAreaData* area = &m_wind2ndData->m_areaData;
    area->m_offsetPos.m_x = 0.0f;
    area->m_offsetPos.m_y = 0.0f;
    float left = deadRange.m_left;
    float right = deadRange.m_right;
    left = __fabsf(left);
    right = __fabsf(right);
    if (left > right) {
        area->m_range.m_x = 500.0f + 2.0f * left;
    } else {
        area->m_range.m_x = 500.0f + 2.0f * right;
    }
    float up = deadRange.m_up;
    float down = deadRange.m_down;
    up = __fabsf(up);
    down = __fabsf(down);
    if (up > down) {
        area->m_range.m_y = 500.0f + 2.0f * up;
    } else {
        area->m_range.m_y = 500.0f + 2.0f * down;
    }
    m_wind2ndTrigger = g_stTriggerMng->createTrigger(Gimmick::Area_Wind_2nd, -1);
    if (m_wind2ndTrigger == NULL) {
        return false;
    }
    m_wind2ndTrigger->setWindTrigger(m_wind2ndData);
    return true;
}

void stMelee::updateWind2ndOnly() {
    if (m_wind2ndTrigger && m_wind2ndData) {
        m_wind2ndTrigger->setWindParam(m_wind2ndData, 0);
    }
}

void stMelee::zoomOutCamera(float verticalRotationFactor, float horizontalRotationFactor) {
    cmStageParam* param = m_cameraParam1;
    if (param != NULL) {
        m_savedVerticalRotationFactor = param->m_verticalRotationFactor;
        m_savedHorizontalRotationFactor = param->m_horizontalRotationFactor;
        param->m_verticalRotationFactor = verticalRotationFactor;
        param->m_horizontalRotationFactor = horizontalRotationFactor;
    }
}

void stMelee::zoomInCamera() {
    cmStageParam* param = m_cameraParam1;
    if (param != NULL) {
        param->m_verticalRotationFactor = m_savedVerticalRotationFactor;
        param->m_horizontalRotationFactor = m_savedHorizontalRotationFactor;
    }
}

void stMelee::processBegin() {
    stCommonGimmick::processBegin();
}

void stMelee::processUpdate() {
    if (m_isPaused != true) {
        float deltaFrame = g_GameGlobal->getGameFrameDelta();
        deltaFrame *= g_GameGlobal->m_stageData->m_motionRatio;
        deltaFrame *= g_GameGlobal->m_stageData->m_motionSubRatio;
        g_ecMgr->pushsetCurrentGroup(0x2000000);
        update(deltaFrame);
        g_ecMgr->popCurrentGroup();
    }
}

void stMelee::update(float deltaFrame) { }

bool stMelee::getPlayerPositionCore(int playerNo, Vec3f* pos, int kind) {
    ftManager* manager = g_ftManager;
    int entryId = manager->getEntryId(playerNo);
    if (entryId == -1) {
        return false;
    }
    if (!manager->isFighterActivate(entryId, -1)) {
        return false;
    }
    if (!manager->isFighterPositionAccessable(entryId, -1)) {
        return false;
    }
    Fighter* fighter = manager->getFighter(entryId, -1);
    if (fighter != NULL) {
        Vec3f result;
        switch (kind) {
            case 0:
                result = soExternalValueAccesser::getPos(fighter);
                break;
            case 1:
                result = ftExternalValueAccesser::getHipPos(fighter);
                break;
            case 2:
                result = ftExternalValueAccesser::getCursorPos(fighter);
                break;
        }
        *pos = result;
        return true;
    }
    return false;
}

bool stMelee::getPlayerPositionEntryId(int entryId, Vec3f* pos) {
    if (entryId == -1) {
        return false;
    }
    ftManager* manager = g_ftManager;
    if (!manager->isFighterActivate(entryId, -1)) {
        return false;
    }
    if (!manager->isFighterPositionAccessable(entryId, -1)) {
        return false;
    }
    Fighter* fighter = manager->getFighter(entryId, -1);
    if (fighter != NULL) {
        Vec3f result;
        result = soExternalValueAccesser::getPos(fighter);
        *pos = result;
        return true;
    }
    return false;
}

bool stMelee::getPlayerPosition(int playerNo, Vec3f* pos) {
    return getPlayerPositionCore(playerNo, pos, 0);
}

bool stMelee::getPlayerHipPosition(int playerNo, Vec3f* pos) {
    return getPlayerPositionCore(playerNo, pos, 1);
}

bool stMelee::getPlayerCursorPosition(int playerNo, Vec3f* pos) {
    return getPlayerPositionCore(playerNo, pos, 2);
}

void stMelee::getFighterStartPos(Vec3f* startPos, int fighterIndex) {
    // HYPOTHESIS: index 30 asks for a random restart point (compared unsigned in the original).
    if (fighterIndex == 30u) {
        u32 last = m_lastReStartPosIndex;
        u32 index;
        do {
            index = randi(4);
            m_lastReStartPosIndex = index;
        } while (index == last);
        Stage::getFighterReStartPos(startPos, index);
        startPos->m_y += 20.0f;
    } else {
        Stage::getFighterStartPos(startPos, m_playerPositionIndex[fighterIndex]);
    }
}

void stMelee::getFighterReStartPos(Vec3f* startPos, int fighterIndex) {
    // HYPOTHESIS: index 30 asks for a random restart point (compared unsigned in the original).
    if (fighterIndex == 30u) {
        u32 last = m_lastReStartPosIndex;
        u32 index;
        do {
            index = randi(4);
            m_lastReStartPosIndex = index;
        } while (index == last);
        Stage::getFighterReStartPos(startPos, index);
        startPos->m_y += 20.0f;
    } else {
        Stage::getFighterReStartPos(startPos, fighterIndex);
    }
}

int stMelee::playSeBasic(SndID id, float pan) {
    s32 handle = g_sndSystem->prepareSE(id, -1, -1);
    if (handle == -1) {
        return -1;
    }
    g_sndSystem->setPan(handle, pan);
    g_sndSystem->startSE(handle, 0, 0);
    return handle;
}

void stMelee::stopSeBasic(int handle, float fadeFrames) {
    if (handle != -1) {
        g_sndSystem->stopSE(static_cast<s32>(handle), static_cast<s32>(60.0f * fadeFrames));
    }
}

void stMelee::setSePan(int handle, float pan) {
    if (handle != -1) {
        g_sndSystem->setPan(handle, pan);
    }
}

bool stMelee::checkChangeScene() {
    return false;
}

void stMelee::resetChangeScene() { }

void stMelee::setChangeSceneNumber(s32 n) { }

void stCollisionWork::initialize() {
    m_vtxDatas = NULL;
    m_lineDatas = NULL;
    m_jointDatas = NULL;
    m_vtxLen = 0;
    m_isClosed = false;
}

void stCollisionWork::destroy() {
    // BYTES: the three tables are freed with a plain __dla (no array cookie).
    if (m_vtxDatas != NULL) {
        delete[] reinterpret_cast<u8*>(m_vtxDatas);
    }
    if (m_lineDatas != NULL) {
        delete[] reinterpret_cast<u8*>(m_lineDatas);
    }
    if (m_jointDatas != NULL) {
        delete[] reinterpret_cast<u8*>(m_jointDatas);
    }
    m_vtxDatas = NULL;
    m_lineDatas = NULL;
    m_jointDatas = NULL;
}

bool stCollisionWork::isValid() {
    return m_vtxLen != 0;
}

void stMelee::getItemGenPac(gfArchive** archive) {
    *archive = &m_itemSheetArchive;
}

void stMelee::calcCamera(Vec3f* eye, Vec3f* target, float roll, float fov) {
    gfCameraManager* manager = gfCameraManager::getManager();
    if (manager != NULL && (eye->m_x != target->m_x || eye->m_y != target->m_y || eye->m_z != target->m_z)) {
        gfCamera* camera = manager->getCamera(0);
        camera->m_transformFlag.m_mask = 0x43;
        camera->m_centerPos = *eye;
        camera->m_targetPos = *target;
        u16 flags = camera->unkFA.m_mask;
        camera->m_rot.m_z = roll;
        camera->unkFA.m_mask = flags | 0x42;
        camera->m_fovScale = fov;
        camera->calc();
    }
}

#include <gf/gf_3d_scene.h>
#include <revolution/OS/OSFastCast.h>
// TODO: clean up, give variables real names
namespace jj_238BDC {
extern "C" {
void __ct__15stCommonGimmickFPCcQ26Stages11srStageKind(void*, const char*, int);
extern char __vt__7stMelee[];
extern const float lbl_27_rodata_3930;
extern const float lbl_27_rodata_3934;
extern char* g_GameGlobal;
}
struct SceneFlags { unsigned char high:1; unsigned char copy:1; unsigned char low:6; };
struct stMelee {
char pad0[0x3C]; char* unk3C; char pad40[0x160];
int unk1A0, unk1A4, unk1A8;
unsigned char unk1AC, unk1AD; char pad1AE[6];
int unk1B4, unk1B8, unk1BC, unk1C0, unk1C4, unk1C8, unk1CC;
float unk1D0, unk1D4;
};
extern "C" stMelee* __ct__7stMeleeFPCcQ26Stages11srStageKind(stMelee* self, const char* name, int kind) {
__ct__15stCommonGimmickFPCcQ26Stages11srStageKind(self,name,kind);
self->unk3C=__vt__7stMelee;
self->unk1D0=lbl_27_rodata_3930;
self->unk1D4=lbl_27_rodata_3930;
self->unk1AC=0; self->unk1A0=0; self->unk1A4=0; self->unk1A8=0;
self->unk1AD=0; self->unk1C4=0; self->unk1C8=0;
self->unk1B4=0; self->unk1B8=1; self->unk1BC=2; self->unk1C0=3;
unsigned char* st=*(unsigned char**)(g_GameGlobal+8);
unsigned int t=(st[8]>>2)&0x3F;
switch(t) {
case 0: case 1: case 14: case 23: case 24: case 28: case 33: {
int var=0;
if(st[0x99]!=3) var=1;
if(st[0xF5]!=3) var+=1;
if(st[0x151]!=3) var+=1;
if(st[0x1AD]!=3) var+=1;
unsigned int ia,m;
int n=var-1;
int k=3;
if(n<=3) k=n;
if(k>0) {
m=(unsigned int)(k+1);
for(int cnt=0;cnt<0x20;cnt++) {
ia=(unsigned int)randi(m);
if(ia>=(unsigned int)k) ia=(unsigned int)k;
unsigned int ib=(unsigned int)randi(m);
if(ib>=(unsigned int)k) ib=(unsigned int)k;
char* pa=(char*)self+ia*4;
char* pb=(char*)self+ib*4;
int tmp=*(int*)(pa+0x1B4);
*(int*)(pa+0x1B4)=*(int*)(pb+0x1B4);
*(int*)(pb+0x1B4)=tmp;
}
}
break;
}
}
((SceneFlags*)((char*)g_gfSceneRoot+0x464))->copy=true;
g_soWorld->m_gravityUp=lbl_27_rodata_3934;
g_soWorld->m_gravityDown=lbl_27_rodata_3934;
s_stageScreenNotify.m_stage=(Stage*)self;
g_efScreen->m_notify=&s_stageScreenNotify;
self->unk1CC=0xFFFF;
return self;
}
}

// TODO: clean up, give variables real names
namespace jj_2394CC {
struct Rect {
    float left, right, up, down;
};

struct cmAIController {
    unsigned char pad[0x94];
    unsigned char flags;
    unsigned char pad95[0xF3];
    Rect range;
};

extern cmAIController* g_cmAIController;

extern "C" void setCameraLimitRange__7stMeleeFffff(
    void*, float a, float b, float c, float d)
{
    cmAIController* camera = g_cmAIController;
    if (camera) {
        Rect range;
        range.left = camera->range.left;
        range.right = camera->range.right;
        camera->flags |= 2;
        range.left = a;
        range.right = b;
        range.up = c;
        range.down = d;
        camera->range = range;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_239E58 {

extern "C" {
extern const float lbl_27_rodata_3930[];
float SinFIdx__Q24nw4r4mathFf(float);
float CosFIdx__Q24nw4r4mathFf(float);

void fn_27_239E58(void*, float* out, int mode,
                  float start, float end, float t) {
    const float* data = lbl_27_rodata_3930;
    if (out != 0) {
        if (t < data[0]) t = data[0];
        if (t > data[1]) t = data[1];

        float delta = end - start;
        switch (mode) {
        case 1: {
            t = data[13] * t;
            unsigned short angle = __OSf32tou16(t);
            t = SinFIdx__Q24nw4r4mathFf(data[14] * __OSu16tof32(&angle));
            break;
        }
        case 2: {
            unsigned short angle = __OSf32tou16(data[13] * t);
            t = CosFIdx__Q24nw4r4mathFf(data[14] * __OSu16tof32(&angle));
            break;
        }
        }
        *out = start + delta * t;
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_239FEC {
typedef unsigned long long u64;

extern "C" {
extern void* g_ftManager;
int getEntryId__9ftManagerFi(void*, int);
u64 getFighterRhombusCenterPos__9ftManagerCFii(void*, int, int);
extern float lbl_27_rodata_3930;
}

union Position2 {
    u64 bits;
    struct {
        float x, y;
    } pos;
};

extern "C" void fn_27_239FEC(void*, int slot, float* out) {
    void* manager = g_ftManager;
    Position2 p;
    u64 bits = getFighterRhombusCenterPos__9ftManagerCFii(
        manager, getEntryId__9ftManagerFi(manager, slot), -1);
    p = *reinterpret_cast<Position2*>(&bits);

    float z = lbl_27_rodata_3930;
    float y = p.pos.y;
    float x = p.pos.x;

    out[0] = x;
    out[1] = y;
    out[2] = z;
}
}

// BYTES: Stage::setBlendColor(GXColor), whose by-value argument is a pointer to a copy: the original hands over the one
// local color, the member call copies it once more.
extern "C" void setBlendColor__5StageF8_GXColor(Stage* stage, const GXColor* color, u8 unused1, u8 unused2);

// Forwards the screen fills of efScreen to the stage's blend color: 0 enables it (from a transparent color), 1 updates
// it, 2 disables it.
void StageScreenNotify::notify(int state, GXColor* color) {
    switch (state) {
        case 0:
            m_stage->setBlendColorEnable();
            color->a = 0;
        case 1: {
            u8 a, b, g, r;
            r = color->r;
            g = color->g;
            b = color->b;
            a = color->a;
            GXColor blend;
            blend.r = r;
            blend.g = g;
            blend.b = b;
            blend.a = a;
            // MATCH-ONLY: the two extra arguments (which the callee does not take) keep g and r in r5 and r6.
            setBlendColor__5StageF8_GXColor(m_stage, &blend, g, r);
            break;
        }
        case 2:
            m_stage->setBlendColorDisable();
            break;
    }
}

void stMelee::resetCameraLimitRange() {
    cmAIController* camera = g_cmAIController;
    if (camera) {
        camera->unk94_02 = 0;
        camera->unk188.m_left = -3.4028235e38f;
        camera->unk188.m_right = 3.4028235e38f;
        camera->unk188.m_up = 3.4028235e38f;
        camera->unk188.m_down = -3.4028235e38f;
    }
}

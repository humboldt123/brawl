#include <so/kinetic/so_kinetic_module_impl.h>
#include <types.h>
#include <ft/ft_area_gimmick_term.h>
#include <ft/ft_util.h>
#include <math.h>
#include <nw4r/math/math_arithmetic.h>
#include <so/so_gimmick_event_presenter.h>

#include <so/so_module_accesser.h>
#include <st/st_area_manager.h>
#include <ft/fighter.h>

// Existing effect routine in fighter.cpp.
extern "C" int fn_27_13BF9C(Fighter* fighter, u32 kind, float value);

inline soGimmickEventPresenter::soGimmickEventPresenter(int manageID, int sendID)
    : soEventPresenter<soGimmickEventObserver>(static_cast<s16>(manageID), 3, soEventPresenterLocalStore), m_sendID(sendID) {
}

// HYPOTHESIS: shared tail of the simple terms: forward the area parameters to the work module
static inline void setTermWork(soModuleAccesser* accesser, ftAreaGimmickTermParam* param) {
    accesser->getWorkManageModule().setInt(param->m_4, 0x10000015);
    accesser->getWorkManageModule().setInt(param->m_8, 0x10000016);
    accesser->getWorkManageModule().setInt(param->m_2, 0x10000017);
}

#include <so/situation/so_situation_module_impl.h>
#include <so/controller/so_controller_module_impl.h>
#include <ft/ft_common_data_accesser.h>
#include <so/stageobject.h>
#include <so/so_value_accesser.h>
#include <so/ground/so_ground_module_impl.h>

// HYPOTHESIS: view of ftStatusFlagData exposing the bit the ladder terms test
struct ftStatusFlagDataDoor {
    u32 : 31;
    u32 isDoor : 1;
};

struct ftStatusFlagDataLadder {
    u32 : 3;
    u32 isLadder : 1;
};

#include <ft/ft_manager.h>
#include <so/controller/so_controller_impl.h>

// HYPOTHESIS: shared entry check of the door-style terms (owner player, ground/stick/button conditions from the flags)
static inline bool checkTermEntry(soModuleAccesser* accesser, ftAreaGimmickTermParam* param) {
    if (param->m_c != -1) {
        ftManager* manager = g_ftManager;
        if (param->m_c != manager->getPlayerNo(accesser->getWorkManageModule().getInt(0x10000000))) {
            return false;
        }
    }
    if (!(param->m_10 & 8)) {
        if (accesser->m_stageObject->soGetSubKind() == 0xF) {
            if (accesser->getWorkManageModule().isFlag(0x1200002E) == 1) {
                return false;
            }
        }
    }
    if (param->m_10 & 2) {
        if (accesser->getSituationModule().getKind() != 0) {
            return false;
        }
    }
    if (param->m_10 & 1) {
        if (accesser->getControllerModule().getStickY() < 0.9f) {
            return false;
        }
    }
    if (param->m_10 & 4) {
        soControllerModule& controller = accesser->getControllerModule();
        u32 mask = soController::getButtonMask(soController::PadButton(0));
        u32 trigger = controller.getTrigger();
        if (!(trigger & mask)) {
            return false;
        }
    }
    return true;
}

extern ftAreaGimmickTerm* lbl_27_data_2DBE0[16];

ftAreaGimmickTerm* ftAreaGimmickTerm::getTerm(int index) {
    return lbl_27_data_2DBE0[index];
}


template class soEventPresenter<soGimmickEventObserver>;

soGimmickEventPresenter::~soGimmickEventPresenter() {
}

void ftAreaGimmickTermNull::term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
}

bool ftAreaGimmickTermNull::isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
    return false;
}

ftAreaGimmickTermNull::~ftAreaGimmickTermNull() {
}

class ftAreaGimmickTermDoor : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermDoor() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0xBF, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        int status = accesser->getStatusModule().getStatusKind();
        if (status != 0xBF && checkTermEntry(accesser, param) == true) {
            if (reinterpret_cast<const ftStatusFlagDataDoor*>(g_ftCommonDataAccesser.getFtStatusData(static_cast<ftKind>(accesser->m_stageObject->soGetSubKind()), status))->isDoor) {
                return accesser->getGroundModule().isOnDynamicCollision(0) != 1;
            }
        }
        return false;
    }
    virtual ~ftAreaGimmickTermDoor() { }
};

class ftAreaGimmickTermBarrel : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermBarrel() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0xC0, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        if (accesser->getStatusModule().getStatusKind() != 0xC0) {
            if (accesser->getWorkManageModule().getInt(0x1000000E) <= 0) {
                return true;
            }
        } else if (accesser->getWorkManageModule().getInt(0x20000000) == 2) {
            if (accesser->getWorkManageModule().getInt(0x1000000E) <= 0) {
                return true;
            }
        }
        return false;
    }
    virtual ~ftAreaGimmickTermBarrel() { }
};

class ftAreaGimmickTermCatapult : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermCatapult() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0xC1, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        if (accesser->getStatusModule().getStatusKind() != 0xC1 && accesser->getWorkManageModule().getInt(0x1000000F) <= 0) {
            return true;
        }
        return false;
    }
    virtual ~ftAreaGimmickTermCatapult() { }
};

class ftAreaGimmickTermLadderBottom : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermLadderBottom() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0x93, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        int status = accesser->getStatusModule().getStatusKind();
        if (!reinterpret_cast<const ftStatusFlagDataLadder*>(g_ftCommonDataAccesser.getFtStatusData(static_cast<ftKind>(accesser->m_stageObject->soGetSubKind()), status))->isLadder) {
            return false;
        }
        if (accesser->getSituationModule().getKind() == 0 && accesser->getGroundModule().isPassableGround(0) == 1) {
            float threshold = soValueAccesser::getConstantFloat(accesser, 0xD16, 0);
            if (accesser->getControllerModule().getStickY() <= -threshold) {
                return true;
            }
        }
        return false;
    }
    virtual ~ftAreaGimmickTermLadderBottom() { }
};

class ftAreaGimmickTermLadder : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermLadder() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0x92, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        int status = accesser->getStatusModule().getStatusKind();
        if (!reinterpret_cast<const ftStatusFlagDataLadder*>(g_ftCommonDataAccesser.getFtStatusData(static_cast<ftKind>(accesser->m_stageObject->soGetSubKind()), status))->isLadder) {
            return false;
        }
        if (accesser->getWorkManageModule().getInt(0x10000011) <= 0) {
            float stickY = accesser->getControllerModule().getStickY();
            float threshold = soValueAccesser::getConstantFloat(accesser, 0xD16, 0);
            int situation = accesser->getSituationModule().getKind();
            if (situation == 0) {
                if (stickY >= threshold) {
                    return true;
                }
            } else if (situation == 2 || situation == 3) {
                if ((float) fabs(stickY) >= threshold) {
                    return true;
                }
            }
        }
        return false;
    }
    virtual ~ftAreaGimmickTermLadder() { }
};

// BYTES: keeping Spring's isTerm inline puts the entry threshold before the Toss constants in the float pool.
class ftAreaGimmickTermSpring : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermSpring() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2);
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        int status = accesser->getStatusModule().getStatusKind();
        if (g_ftCommonDataAccesser.getFtStatusData(static_cast<ftKind>(accesser->m_stageObject->soGetSubKind()), status)->unk4_3) {
            return false;
        }
        if (status != 0xC3 && accesser->getWorkManageModule().getInt(0x10000012) <= 0) {
            if (accesser->getSituationModule().getKind() == 2) {
                bool result = false;
                if (param2->m_e < -1) {
                    float speedY = accesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(-1)).m_y;
                    if (speedY < 0.0f) {
                        result = true;
                    }
                }
                if (result) {
                    return true;
                }
            } else if (accesser->getSituationModule().getKind() == 0) {
                if (param2->m_e < -1) {
                    return true;
                }
            }
        }
        return false;
    }
    virtual ~ftAreaGimmickTermSpring() { }
};

class ftAreaGimmickTermTruck : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermTruck() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0xC2, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        return accesser->getStatusModule().getStatusKind() != 0xC2;
    }
    virtual ~ftAreaGimmickTermTruck() { }
};

class ftAreaGimmickTermElevator : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermElevator() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        soGimmickEventPresenter presenter(param->m_8, -1);
        if (m_flag > 0) {
            soGimmickElevatorEventArgs_Up args;
            presenter.presentEventGimmick(&args, accesser, -1);
        } else {
            soGimmickElevatorEventArgs_Down args;
            presenter.presentEventGimmick(&args, accesser, -1);
        }
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        if (accesser->getSituationModule().getKind() == Situation_Ground) {
            m_flag = 0;
            if (accesser->getControllerModule().getStickY() < -0.5f) {
                soGimmickEventPresenter presenter(param->m_8, -1);
                soGimmickElevatorEventArgs_On args;
                presenter.presentEventGimmick(&args, accesser, -1);
                if (args.m_canGoDown == true) {
                    m_flag = -1;
                }
            } else if (accesser->getControllerModule().getStickY() > 0.5f) {
                soGimmickEventPresenter presenter(param->m_8, -1);
                soGimmickElevatorEventArgs_On args;
                presenter.presentEventGimmick(&args, accesser, -1);
                if (args.m_canGoUp == true) {
                    m_flag = 1;
                }
            }
            if (m_flag != 0) {
                accesser->getControllerModule().resetFlickY();
                return true;
            }
        }
        return false;
    }
    // HYPOTHESIS: runtime state of the elevator term (makes the object 12 bytes, as the original static is laid out)
    s8 m_flag;
    int m_value;
    virtual ~ftAreaGimmickTermElevator() { }
};

class ftAreaGimmickTermPeripheralLock : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermPeripheralLock() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        setTermWork(accesser, param);
        accesser->getStatusModule().changeStatusRequest(0xC6, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        if (accesser->getStatusModule().getStatusKind() != 0xC6 && accesser->getCollisionHitModule().getTotalStatus(0) == 0) {
            return true;
        }
        return false;
    }
    virtual ~ftAreaGimmickTermPeripheralLock() { }
};

class ftAreaGimmickTermTread : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermTread() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        accesser->getStatusModule().changeStatusRequest(0x6D, accesser);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        return ftUtil::checkTread(accesser, 1);
    }
    virtual ~ftAreaGimmickTermTread() { }
};

class ftAreaGimmickTermHeal : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermHeal() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) {
        stHitPointEffectData data;
        if (stAreaManager::getInstance()->getHitPointEffect(param2->m_4, &data) == true) {
            if (data.m_damage < 0.0f) {
                if (accesser->getDamageModule().getDamage(0) <= 0.0f) {
                    return;
                }
            } else if (data.m_damage > 0.0f && accesser->getCollisionHitModule().getTotalStatus(0) != 0) {
                return;
            }
            int handle = accesser->getWorkManageModule().getInt(0x10000032);
            bool create = handle == 0 ? true : !accesser->getEffectModule().isExistEffect(handle);
            int effect = fn_27_13BF9C(&dynamic_cast<Fighter&>(*accesser->m_stageObject), create, data.m_damage);
            if (create == true) {
                accesser->getWorkManageModule().setInt(effect, 0x10000032);
            }
            accesser->getWorkManageModule().setInt(data.m_serialHitFrame, 0x10000026);
        }
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2);
    virtual ~ftAreaGimmickTermHeal() { }
};

// BYTES: the entry checks load the independent area parameters across the prologue stores.
class ftAreaGimmickTermToss : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermToss() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
        stMovementData data;
        if (stAreaManager::getInstance()->getMovementArea(param2->m_4, &data) == true &&
            data.m_speed > 0.0f && data.m_taskId != accesser->m_stageObject->m_taskId) {
            accesser->getSituationModule().setKind(Situation_Air, false);
            accesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
            float angle = data.m_vector;
            if (param->m_2 == Gimmick::Area_Yuka) {
                float offset = 8.0f * param2->m_10.m_x;
                const float& upper = 45.0f;
                const float& lower = -45.0f;
                const float& aboveLower = offset - lower;
                float limited = nw4r::math::FSelect(aboveLower, offset, lower);
                const float& aboveUpper = limited - upper;
                float adjustment = nw4r::math::FSelect(aboveUpper, upper, limited);
                angle += adjustment;
            }
            Vec2f rotated;
            Vec2f speed(data.m_speed, 0.0f);
            speed.rot(0.017453292f * angle, &rotated);
            Vec3f velocity(rotated.m_x, rotated.m_y, 0.0f);
            accesser->getKineticModule().addSpeedOutside(soKineticEnergy::Outside_Attack, &velocity);
        }
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
        return checkTermEntry(accesser, param) == true;
    }
    virtual ~ftAreaGimmickTermToss() { }
};

class ftAreaGimmickTermSimpleBootArea : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermSimpleBootArea() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
        // The original also passes a stack address in r6. The stage manager ignores it.
        stAreaManager::getInstance()->setValidTriggerfromAreaID(param->m_4, param2->m_4);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
        return checkTermEntry(accesser, param);
    }
    virtual ~ftAreaGimmickTermSimpleBootArea() { }
};

class ftAreaGimmickTermSimpleBootYakumono : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermSimpleBootYakumono() : ftAreaGimmickTerm(false) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
        soGimmickEventPresenter presenter(param->m_8, -1);
        soGimmickEventArgs_Boot args;
        presenter.presentEventGimmick(&args, accesser, -1);
    }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
        return checkTermEntry(accesser, param);
    }
    virtual ~ftAreaGimmickTermSimpleBootYakumono() { }
};

static ftAreaGimmickTermNull sNull;
static ftAreaGimmickTermDoor sDoor;
static ftAreaGimmickTermBarrel sBarrel;
static ftAreaGimmickTermCatapult sCatapult;
static ftAreaGimmickTermLadder sLadder;
static ftAreaGimmickTermLadderBottom sLadderBottom;
static ftAreaGimmickTermSpring sSpring;
static ftAreaGimmickTermTruck sTruck;
static ftAreaGimmickTermElevator sElevator;
static ftAreaGimmickTermPeripheralLock sPeripheralLock;
static ftAreaGimmickTermTread sTread;
static ftAreaGimmickTermHeal sHeal;
static ftAreaGimmickTermToss sToss;
static ftAreaGimmickTermSimpleBootArea sSimpleBootArea;
static ftAreaGimmickTermSimpleBootYakumono sSimpleBootYakumono;

struct ftAreaGimmickTermTableInit {
    ftAreaGimmickTermTableInit() {
        lbl_27_data_2DBE0[0] = &sNull;
        lbl_27_data_2DBE0[2] = &sNull;
    }
};
static ftAreaGimmickTermTableInit sTableInit;

void ftAreaGimmickTermSpring::term(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
    setTermWork(accesser, param);
    accesser->getStatusModule().changeStatusRequest(0xC3, accesser);
}

bool ftAreaGimmickTermHeal::isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* __restrict param, ftAreaGimmickTermParam2* param2) {
    return accesser->getWorkManageModule().getInt(0x10000026) <= 0;
}

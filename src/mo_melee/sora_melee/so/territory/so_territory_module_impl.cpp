// The sora_melee unit has its own out-of-line accessors (see the header).
#define SO_TERRITORY_MODULE_IMPL_OUT_OF_LINE
#define SO_TERRITORY_MODULE_IMPL_UNIT
#include <so/territory/so_territory_module_impl.h>
#include <types.h>

soTerritoryModuleImpl::soTerritoryModuleImpl(soModuleAccesser* acc, void* territoryData, void* __restrict createTerritory,
                                             int center, int top, int bottom, int right, int left)
    : soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
      m_moduleAccesser(acc), m_rect(*static_cast<soHyp::soTerritoryRect*>(createTerritory)),
      m_territoryData(static_cast<u32*>(territoryData)), m_position(Vec3f(0.0f, 0.0f, 0.0f)),
      m_isCreated(false), m_isActive(true), m_centerArea(center), m_topArea(top), m_bottomArea(bottom),
      m_rightArea(right), m_leftArea(left) {
    acc->getAreaModule().isNull();
    if (m_rect.m_left >= m_rect.m_right) {
        m_isActive = false;
    }
    if (m_rect.m_top <= m_rect.m_bottom) {
        m_isActive = false;
    }
}

soTerritoryModuleImpl::~soTerritoryModuleImpl() { }

void soTerritoryModuleImpl::createAreaDataSetAll() {
    float halfHeight, halfWidth;
    halfWidth = (m_rect.m_right - m_rect.m_left) / 2.0f;
    halfHeight = (m_rect.m_top - m_rect.m_bottom) / 2.0f;
    Vec3f center;
    center.m_x = m_rect.m_left + halfWidth;
    center.m_y = m_rect.m_bottom + halfHeight;
    float bounds[4] = { -halfWidth, halfWidth, halfHeight, -halfHeight };

    createAreaDataSet(m_centerArea, center.m_x, center.m_y, bounds[1] - bounds[0], bounds[2] - bounds[3]);
    createAreaDataSet(m_topArea, center.m_x, center.m_y + (bounds[2] + (m_territoryData[1] >> 1)),
                      (bounds[1] + m_territoryData[1]) - (bounds[0] - m_territoryData[1]), m_territoryData[1]);
    createAreaDataSet(m_bottomArea, center.m_x, center.m_y + (bounds[3] - (m_territoryData[1] >> 1)),
                      (bounds[1] + m_territoryData[1]) - (bounds[0] - m_territoryData[1]), m_territoryData[1]);
    createAreaDataSet(m_rightArea, center.m_x + (bounds[1] + (m_territoryData[1] >> 1)), center.m_y,
                      m_territoryData[1], (bounds[2] + m_territoryData[1]) - (bounds[3] - m_territoryData[1]));
    createAreaDataSet(m_leftArea, center.m_x + (bounds[0] - (m_territoryData[1] >> 1)), center.m_y,
                      m_territoryData[1], (bounds[2] + m_territoryData[1]) - (bounds[3] - m_territoryData[1]));
}

bool soTerritoryModuleImpl::isObserv(char unk1) {
    return unk1 == 0x15;
}

soHyp::soTerritoryRect* soTerritoryModuleImpl::getRect() {
    return &m_rect;
}

void soTerritoryModuleImpl::initAreaInstance() {
    soAreaModule& areas = m_moduleAccesser->getAreaModule();
    if (m_centerArea != -1) areas.enableArea(m_centerArea, false, -1);
    if (m_topArea != -1) areas.enableArea(m_topArea, false, -1);
    if (m_bottomArea != -1) areas.enableArea(m_bottomArea, false, -1);
    if (m_rightArea != -1) areas.enableArea(m_rightArea, false, -1);
    if (m_leftArea != -1) areas.enableArea(m_leftArea, false, -1);
}

void soTerritoryModuleImpl::activate() {
    initAreaInstance();
}

static inline u32 test(int area, u32 mask, u8 active) {
    return active == 0 ? 0 : ((1u << area) & mask) != 0;
}

void soTerritoryModuleImpl::createTerritory(int updateShape) {
    const soModuleEnumeration* modules = m_moduleAccesser->m_enumerationStart;
    float scale = 0.5f;
    float halfWidth = m_rect.m_right - m_rect.m_left;
    halfWidth *= scale;

    float range[4];
    range[0] = -halfWidth;
    range[1] = halfWidth;
    range[2] = m_rect.m_top - m_rect.m_bottom;
    range[2] *= scale;
    range[3] = -range[2];

    soAreaModule& areas = *modules->m_areaModule;
    m_position = modules->m_postureModule->getPos();

    int center = m_centerArea;
    if (center != -1) {
        areas.resetArea(center);
        if (test(center, m_territoryData[0], m_isActive) == 1)
            areas.enableArea(center, 1, -1);
        else
            areas.enableArea(center, 0, -1);

        if (test(m_centerArea, m_territoryData[0], m_isActive) == 1 && static_cast<u32>(updateShape) == 1) {
            Vec2f pos(0.0f, 0.0f);
            Vec2f size(range[1] - range[0], range[2] - range[3]);
            areas.setAreaShape(m_centerArea, &pos, &size);
        }
    }

    int top = m_topArea;
    if (top != -1) {
        areas.resetArea(top);
        if (test(top, m_territoryData[0], m_isActive) == 1)
            areas.enableArea(top, 1, -1);
        else
            areas.enableArea(top, 0, -1);

        if (test(m_topArea, m_territoryData[0], m_isActive) == 1 && static_cast<u32>(updateShape) == 1) {
            Vec2f pos;
            pos.m_y = range[2] + (float)(m_territoryData[1] >> 1);
            pos.m_x = 0.0f;
            Vec2f size((range[1] + (float)m_territoryData[1]) -
                          (range[0] - (float)m_territoryData[1]),
                      (float)m_territoryData[1]);
            areas.setAreaShape(m_topArea, &pos, &size);
        }
    }

    int bottom = m_bottomArea;
    if (bottom != -1) {
        areas.resetArea(bottom);
        if (test(bottom, m_territoryData[0], m_isActive) == 1)
            areas.enableArea(bottom, 1, -1);
        else
            areas.enableArea(bottom, 0, -1);

        if (test(m_bottomArea, m_territoryData[0], m_isActive) == 1 && static_cast<u32>(updateShape) == 1) {
            Vec2f pos;
            pos.m_y = range[3] - (float)(m_territoryData[1] >> 1);
            pos.m_x = 0.0f;
            Vec2f size((range[1] + (float)m_territoryData[1]) -
                          (range[0] - (float)m_territoryData[1]),
                      (float)m_territoryData[1]);
            areas.setAreaShape(m_bottomArea, &pos, &size);
        }
    }

    int right = m_rightArea;
    if (right != -1) {
        areas.resetArea(right);
        if (test(right, m_territoryData[0], m_isActive) == 1)
            areas.enableArea(right, 1, -1);
        else
            areas.enableArea(right, 0, -1);

        if (test(m_rightArea, m_territoryData[0], m_isActive) == 1 && static_cast<u32>(updateShape) == 1) {
            Vec2f pos;
            pos.m_x = range[1] + (float)(m_territoryData[1] >> 1);
            pos.m_y = 0.0f;
            Vec2f size((float)m_territoryData[1],
                      (range[2] + (float)m_territoryData[1]) -
                          (range[3] - (float)m_territoryData[1]));
            areas.setAreaShape(m_rightArea, &pos, &size);
        }
    }

    int left = m_leftArea;
    if (left != -1) {
        areas.resetArea(left);
        if (test(left, m_territoryData[0], m_isActive) == 1)
            areas.enableArea(left, 1, -1);
        else
            areas.enableArea(left, 0, -1);

        if (test(m_leftArea, m_territoryData[0], m_isActive) == 1 && static_cast<u32>(updateShape) == 1) {
            Vec2f pos;
            pos.m_x = range[0] - (float)(m_territoryData[1] >> 1);
            pos.m_y = 0.0f;
            Vec2f size((float)m_territoryData[1],
                      (range[2] + (float)m_territoryData[1]) -
                          (range[3] - (float)m_territoryData[1]));
            areas.setAreaShape(m_leftArea, &pos, &size);
        }
    }

    m_isCreated = true;
}

void soTerritoryModuleImpl::setEnable(int enable) {
    soAreaModule& areas = m_moduleAccesser->getAreaModule();
    if (m_centerArea != -1 && test(m_centerArea, m_territoryData[0], m_isActive) == 1) {
        areas.enableArea(m_centerArea, enable, -1);
    }
    if (m_topArea != -1 && test(m_topArea, m_territoryData[0], m_isActive) == 1) {
        areas.enableArea(m_topArea, enable, -1);
    }
    if (m_bottomArea != -1 && test(m_bottomArea, m_territoryData[0], m_isActive) == 1) {
        areas.enableArea(m_bottomArea, enable, -1);
    }
    if (m_rightArea != -1 && test(m_rightArea, m_territoryData[0], m_isActive) == 1) {
        areas.enableArea(m_rightArea, enable, -1);
    }
    if (m_leftArea != -1 && test(m_leftArea, m_territoryData[0], m_isActive) == 1) {
        areas.enableArea(m_leftArea, enable, -1);
    }
}

bool soTerritoryModuleImpl::isTouch(int mask) {
    int ids[4] = { m_topArea, m_bottomArea, m_rightArea, m_leftArea };
    if (isOutSide() == true) {
        return false;
    }
    for (int i = 0; i < 4; i++) {
        int id = ids[i];
        if (id != -1 && test(id, mask, m_isActive) && checkArea(id) == true) {
            return true;
        }
    }
    return false;
}

bool soTerritoryModuleImpl::isOutSide() {
    if (m_centerArea == -1) {
        return true;
    }
    return checkArea(m_centerArea) != true;
}

bool soTerritoryModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser*, soAnimCmdEventS32) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    s8 type = acmd->getType();
    acmd->getArgNum();
    if (type <= -1 || type >= 2) {
        return false;
    }
    switch (type) {
    case 0:
        createTerritory(m_isCreated);
        return true;
    case 1: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        setEnable(acGetCmdArg(args, 0).getIntData() != 0);
        return true;
    }
    }
    return false;
}

void soTerritoryModuleImpl::setRect(soHyp::soTerritoryRect* __restrict rect) {
    m_rect = *rect;
}

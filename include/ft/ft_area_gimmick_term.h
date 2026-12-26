#pragma once

#include <so/so_null.h>

class soModuleAccesser;
struct soGimmickEventArgs;

// HYPOTHESIS: parameter block read by the term functions (stage gimmick area data)
struct ftAreaGimmickTermParam {
    u8 m_gimmickClass; // selects the kind table of ftAreaModuleImpl::check
    u8 m_priority;     // 0..3; the lowest is tried first
    u16 m_2;
    int m_4;
    int m_8;
    int m_c;
    u16 m_10;
};

// HYPOTHESIS: second parameter block of the term functions
struct ftAreaGimmickTermParam2 {
    int m_0;
    int m_4;
    int m_8;
    u8 m_c;
    u8 m_d;
    s8 m_e;
    u8 m_f;
    // HYPOTHESIS: one two-float value: the copies in ftAreaModuleImpl::check move both words together.
    struct {
        float m_x;
        float m_y;
    } m_10;
};

class ftAreaGimmickTerm : public soNullable {
public:
    ftAreaGimmickTerm(bool isNull) : soNullable(isNull) { }
    virtual ~ftAreaGimmickTerm() { }
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) = 0;
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2) = 0;

    // HYPOTHESIS: table of terms indexed by id
    static ftAreaGimmickTerm* getTerm(int index);
};

class ftAreaGimmickTermNull : public ftAreaGimmickTerm {
public:
    ftAreaGimmickTermNull() : ftAreaGimmickTerm(true) { }
    virtual void term(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2);
    virtual bool isTerm(soModuleAccesser* accesser, ftAreaGimmickTermParam* param, ftAreaGimmickTermParam2* param2);
    virtual ~ftAreaGimmickTermNull();
};

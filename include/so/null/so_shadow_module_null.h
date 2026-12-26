#pragma once

// The null object of soShadowModule.
// Included at the end of the interface's own header, as before; so_null.cpp includes it at its place in the original
// class order (the weak copies come out class by class, the last defined first).

class soShadowModuleNull : public soShadowModule {
public:
#ifdef SO_NULL_UNIT
    soShadowModuleNull() { }
#endif
    static soShadowModuleNull* getNullInstance();
    virtual ~soShadowModuleNull() { }
    virtual void activate() { }
    virtual void deactivate() { }
    virtual void setActive(bool) { }
    virtual void setActiveStatus(int status) { }
    virtual void update() { }
    virtual void setSize(float) { }
    virtual void setNode(int node) { }
    virtual void setSizeMinMax(float, float) { }
    virtual void setYOffset(float) { }
    virtual void setGroundRef(int) { }
    virtual void setSizeMul(float) { }
    virtual void setGroundPokemon(int) { }
    virtual int getMode() { return 0; }
    virtual void setIgnoreMode(int) { }
    virtual bool isDispProjection() { return false; }
};

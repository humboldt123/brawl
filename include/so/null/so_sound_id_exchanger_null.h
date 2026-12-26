#pragma once

// The null object of soSoundIdExchanger.
// Included at the end of the interface's own header, as before; so_null.cpp includes it at its place in the original
// class order (the weak copies come out class by class, the last defined first).

class soSoundIdExchangerNull : public soSoundIdExchanger {
public:
#ifdef SO_NULL_UNIT
    soSoundIdExchangerNull() : soSoundIdExchanger(true) { }
#endif
    static soSoundIdExchangerNull* getNullInstance();
    virtual ~soSoundIdExchangerNull() { }
    virtual SndID getId(SndID sndID, soModuleAccesser* moduleAccesser) { return sndID; }
    virtual int getStepId(int stepId, soModuleAccesser* moduleAccesser) { return stepId; }
    virtual int getLandingId(int landingId, soModuleAccesser* moduleAccesser) { return landingId; }
};

extern soSoundIdExchangerNull g_soSoundIdExchangerNull;

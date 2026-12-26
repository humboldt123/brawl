#pragma once

#include <so/sound/so_sound_module_impl.h>

inline soSoundModule::~soSoundModule() { }

class soSoundModuleNull : public soSoundModule {
public:
    soSoundModuleNull() { }
    virtual ~soSoundModuleNull() { }
    virtual void deactivate() { }
    virtual void activate(Vec3f* pos) { }
    virtual void update(Vec3f* pos) { }
    virtual void setPos(Vec3f* pos, int) { }
    virtual int playSE(SndID sndId, bool, bool, int) { return -1; }
    virtual int playSENo3d(SndID sndId, bool) { return -1; }
    virtual int playSEPos(SndID sndId, Vec3f* pos, bool, bool, int) { }
    virtual int playStatusSE(SndID sndId, bool, int) { return -1; }
    virtual void setPlayHitSEFlag(bool) { }
    virtual bool getPlayHitSEFlag() { return false; }
    virtual void playHitSE(float, void*) { }
    virtual void playDamageSE(u32 index1, u32 index2) { }
    virtual void setSEVol(int handle, float volume, int) { }
    virtual float getSEVol(int) { return 0.0f; }
    virtual void setSEPitch(float) { }
    virtual void setSEPitch(u32, double) { }
    virtual float getSEPitch() { return 1.0f; }
    virtual void stopStatusSE() { }
    virtual void stopSE(int, int) { }
    virtual void stopSEHandle(int, int) { }
    virtual void setSESpeed(int, float) { }
    virtual void playLandingSE() { }
    virtual void setSoundIdData(SoundIdData*) { }
    virtual soSoundModule::SoundIdData* getSoundIdData() { return 0; }
    virtual void setFixGeneratorStatus() { }
    virtual void setCheckSoundGroup(int) { }
    virtual int getCheckSoundGroup() { return -1; }
    virtual bool isPlay(int) { return false; }
};

#ifndef REVOSDK_WPAD_H
#define REVOSDK_WPAD_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*WPADCallback)(s32 chan, s32 result);

typedef enum {
    WPAD_CHAN_0,
    WPAD_CHAN_1,
    WPAD_CHAN_2,
    WPAD_CHAN_3,
    WPAD_MAX_CONTROLLERS
} WPADChan;

typedef enum {
    WPAD_ERR_CORRUPTED = -7,
    WPAD_ERR_6,
    WPAD_ERR_5,
    WPAD_ERR_INVALID,
    WPAD_ERR_TRANSFER,
    WPAD_ERR_BUSY,
    WPAD_ERR_NO_CONTROLLER,

    WPAD_ERR_OK = 0,
} WPADResult;

typedef enum {
    WPAD_SPEAKER_OFF,
    WPAD_SPEAKER_ON,

    WPAD_SPEAKER_PLAY = 4,
} WPADSpeakerCommand;

s32 WPADControlSpeaker(s32, UNKWORD, WPADCallback);
BOOL WPADCanSendStreamData(s32);
s32 WPADSendStreamData(s32, UNKTYPE*, UNKWORD);

s32 WPADProbe(s32 chan, u32* type);
s32 WPADReadFaceData(s32 chan, void* dst, u32 size, u32 src, WPADCallback cb);

typedef void (*WPADSamplingCallback)(s32 chan);

typedef enum {
    WPAD_DEV_CORE,
    WPAD_DEV_FREESTYLE,
    WPAD_DEV_CLASSIC,

    WPAD_DEV_FUTURE = 251,
    WPAD_DEV_NOT_SUPPORTED = 252,
    WPAD_DEV_NOT_FOUND = 253,
    WPAD_DEV_NULL = 254,
    WPAD_DEV_UNKNOWN = 255,
} WPADDeviceType;

typedef enum {
    WPAD_FMT_CORE_BTN,
    WPAD_FMT_CORE_BTN_ACC,
    WPAD_FMT_CORE_BTN_ACC_DPD,

    WPAD_FMT_FS_BTN,
    WPAD_FMT_FS_BTN_ACC,
    WPAD_FMT_FS_BTN_ACC_DPD,

    WPAD_FMT_CLASSIC_BTN,
    WPAD_FMT_CLASSIC_BTN_ACC,
    WPAD_FMT_CLASSIC_BTN_ACC_DPD,

    WPAD_FMT_BTN_ACC_DPD_EXTENDED,
} WPADDataFormat;

typedef enum {
    WPAD_MOTOR_STOP,
    WPAD_MOTOR_RUMBLE,
} WPADMotorCommand;

typedef enum {
    WPAD_ACC_GRAVITY_UNIT_CORE,
    WPAD_ACC_GRAVITY_UNIT_FS,
} WPADAccGravityUnitType;

typedef struct DPDObject {
    s16 x;      // at 0x0
    s16 y;      // at 0x2
    u16 size;   // at 0x4
    u8 traceId; // at 0x6
} DPDObject;

typedef struct WPADStatus {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[4];                    // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29
} WPADStatus;

typedef struct WPADFSStatus {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[4];                    // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29

    s16 fsAccX;  // at 0x2A
    s16 fsAccY;  // at 0x2C
    s16 fsAccZ;  // at 0x2E
    s8 fsStickX; // at 0x30
    s8 fsStickY; // at 0x31
} WPADFSStatus;

typedef struct WPADCLStatus {
    u16 button;                          // at 0x0
    s16 accX;                            // at 0x2
    s16 accY;                            // at 0x4
    s16 accZ;                            // at 0x6
    DPDObject obj[4];                    // at 0x8
    u8 dev;                              // at 0x28
    s8 err;                              // at 0x29

    u16 clButton;  // at 0x2A
    s16 clLStickX; // at 0x2C
    s16 clLStickY; // at 0x2E
    s16 clRStickX; // at 0x30
    s16 clRStickY; // at 0x32
    u8 clTriggerL; // at 0x34
    u8 clTriggerR; // at 0x35
} WPADCLStatus;

typedef struct WPADAccGravityUnit {
    s16 x; // at 0x0
    s16 y; // at 0x2
    s16 z; // at 0x4
} WPADAccGravityUnit;

void WPADInit(void);
s32 WPADGetStatus(void);
u8 WPADGetSensorBarPosition(void);
void WPADGetAccGravityUnit(s32 chan, u32 type, WPADAccGravityUnit* acc);
WPADSamplingCallback WPADSetSamplingCallback(s32 chan, WPADSamplingCallback callback);
u32 WPADGetDataFormat(s32 chan);
s32 WPADSetDataFormat(s32 chan, u32 fmt);
void WPADControlMotor(s32 chan, u32 command);
void WPADRead(s32 chan, void* status);
u8 WPADGetDpdSensitivity(void);
BOOL WPADIsDpdEnabled(s32 chan);
s32 WPADControlDpd(s32 chan, u32 command, WPADCallback callback);

#ifdef __cplusplus
}
#endif
#endif
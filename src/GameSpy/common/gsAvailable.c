#include <types.h>

#define PACKET_TYPE 0x09
#define MASTER_PORT 27900
#define MAX_RETRIES 1
#define TIMEOUT_TIME 2000

#define AF_INET 2
#define SOCK_DGRAM 2
#define IPPROTO_UDP 17
#define INVALID_SOCKET (-1)
#define INADDR_NONE 0xFFFFFFFF

typedef enum {
    GSIACWaiting,
    GSIACAvailable,
    GSIACUnavailable,
    GSIACTemporarilyUnavailable
} GSIACResult;

typedef struct SOCKADDR_IN {
    u8 sin_len;
    u8 sin_family;
    u16 sin_port;
    u32 sin_addr;
} SOCKADDR_IN;

typedef struct HOSTENT {
    char* h_name;
    char** h_aliases;
    s16 h_addrtype;
    s16 h_length;
    char** h_addr_list;
} HOSTENT;

extern GSIACResult __GSIACResult;

extern char* strcpy(char* dest, const char* src);
extern int sprintf(char* dest, const char* format, ...);
extern unsigned long strlen(const char* str);
extern void* memcpy(void* dest, const void* src, unsigned long count);
extern int memcmp(const void* a, const void* b, unsigned long count);
extern void SocketStartUp(void);
extern int CanReceiveOnSocket(int sock);
extern u32 current_time(void);
extern u16 SOHtoNs(u16 value);
extern u32 inet_addr(const char* name);
extern HOSTENT* gethostbyname(const char* name);
extern int socket(int domain, int type, int protocol);
extern int closesocket(int sock);
extern int sendto(int sock, const void* buf, int len, int flags, const SOCKADDR_IN* to, int toLen);
extern int recvfrom(int sock, void* buf, int len, int flags, SOCKADDR_IN* from, int* fromLen);

char __GSIACGamename[64] = { 0 };
char GSIACHostname[64] = { 0 };

// The one availability check that can be in progress.
static struct {
    int sock;
    SOCKADDR_IN address;
    char packet[64];
    int packetLen;
    u32 sendTime;
    int retryCount;
} AC;

static int get_sockaddrin(const char* host, int port, SOCKADDR_IN* saddr, HOSTENT** savehent) {
    HOSTENT* hent = 0;

    saddr->sin_family = AF_INET;
    saddr->sin_port = SOHtoNs((u16)port);
    saddr->sin_addr = inet_addr(host);
    if (saddr->sin_addr == INADDR_NONE) {
        hent = gethostbyname(host);
        if (hent == 0) {
            return 0;
        }
        saddr->sin_addr = *(u32*)hent->h_addr_list[0];
    }
    if (savehent != 0) {
        *savehent = hent;
    }
    return 1;
}

static void SendPacket(void) {
    sendto(AC.sock, AC.packet, AC.packetLen, 0, &AC.address, sizeof(AC.address));
    AC.sendTime = current_time();
}

// GSIStartAvailableCheck: asks the availability server whether the game's services are up.
void GSIStartAvailableCheckA(const char* gamename) {
    char hostname[64];
    int override;
    int len;

    strcpy(__GSIACGamename, gamename);
    AC.sock = INVALID_SOCKET;
    SocketStartUp();
    override = GSIACHostname[0];
    if (!override) {
        sprintf(hostname, "%s.available.gs.nintendowifi.net", gamename);
    }
    if (!get_sockaddrin(override ? GSIACHostname : hostname, MASTER_PORT, &AC.address, 0)) {
        return;
    }
    AC.sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (AC.sock == INVALID_SOCKET) {
        return;
    }
    AC.packet[0] = PACKET_TYPE;
    len = strlen(gamename);
    memcpy(AC.packet + 5, gamename, len + 1);
    AC.packetLen = 5 + len + 1;
    SendPacket();
    AC.retryCount = 0;
}

static int HandlePacket(char* packet, int len, SOCKADDR_IN* address, u32* disabledServices) {
    u32 flags;

    if (len < 7) {
        return 1;
    }
    if (memcmp(&address->sin_addr, &AC.address.sin_addr, 4) != 0) {
        return 1;
    }
    if (address->sin_port != AC.address.sin_port) {
        return 1;
    }
    if (memcmp(packet, "\xFE\xFD\x09", 3) != 0) {
        return 1;
    }
    flags = (packet[3] << 24) & 0xFF000000;
    flags |= (packet[4] << 16) & 0xFF0000;
    flags |= (packet[5] << 8) & 0xFF00;
    flags |= packet[6] & 0xFF;
    *disabledServices = flags;
    return 0;
}

// GSIAvailableCheckThink: polls for the reply and resends the question once.
GSIACResult GSIAvailableCheckThink(void) {
    char packet[64] __attribute__((aligned(32)));
    SOCKADDR_IN address;
    int len;
    int addressLen;
    u32 disabledServices;

    addressLen = sizeof(address);
    if (AC.sock == INVALID_SOCKET) {
        __GSIACResult = GSIACAvailable;
        return GSIACAvailable;
    }
    if (CanReceiveOnSocket(AC.sock)) {
        len = recvfrom(AC.sock, packet, sizeof(packet), 0, &address, &addressLen);
        if (HandlePacket(packet, len, &address, &disabledServices) == 0) {
            closesocket(AC.sock);
            if (disabledServices & 1) {
                __GSIACResult = GSIACUnavailable;
            } else if (disabledServices & 2) {
                __GSIACResult = GSIACTemporarilyUnavailable;
            } else {
                __GSIACResult = GSIACAvailable;
            }
            return __GSIACResult;
        }
    }
    if (current_time() > AC.sendTime + TIMEOUT_TIME) {
        if (AC.retryCount == MAX_RETRIES) {
            closesocket(AC.sock);
            __GSIACResult = GSIACAvailable;
            return GSIACAvailable;
        }
        SendPacket();
        AC.retryCount++;
    }
    return GSIACWaiting;
}

#include <types.h>

// Names in the map: fn_8038F4C0 NETUnlockCrypto, fn_8038F550 AESiEncryptBlock, fn_8038F7C8 AESiDecryptBlock,
// fn_8038FD64 NETAESCreate, fn_8038FD6C NETAESDelete, fn_8038FD70 NETAESEncrypt, fn_8038FE28 NETAESDecrypt,
// fn_8038FEE0 NETiAESEncryptoBlock, fn_8038FF7C NETiAESDecryptoBlock.

void* memcpy(void*, const void*, u32);
void OSReport(const char* fmt, ...);

extern int lbl_8059FC38;
extern void *IOS_Close(int);
extern char lbl_80491398[];
extern char lbl_8059FC48;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_8038F4C0(void) {
    char *base = lbl_80491398;
    if (lbl_8059FC38 >= 0) {
        void *r = IOS_Close(lbl_8059FC38);
        if (r == 0) {
            lbl_8059FC38 = -1;
            return;
        }
        OSReport(base + 0x10, base + 0x28, 0xA4, base + 0x58);
        OSReport(base + 0x34, r);
        OSReport(&lbl_8059FC48);
    }
}

// The AES half of the library (aes.o and aescbc.o in the map). The tables stay in the unit's data split.
extern const u8 lbl_80415DE0[256];  // S-box
extern const u8 lbl_80415EE0[256];  // inverse S-box
extern const u8 lbl_80415FE0[32];   // round constants
extern const u32 lbl_80416000[256]; // S-box and MixColumns of one byte
extern const u32 lbl_80416400[256]; // inverse S-box and InvMixColumns of one byte
extern char lbl_80491460[];
extern char lbl_804914A8[];
extern char lbl_804914D0[];
extern char lbl_80491500[];

struct NETAESContext;

typedef struct NETAESOps {
    void (*encrypt)(struct NETAESContext* ctx, u32* out, const u32* in);
    void (*decrypt)(struct NETAESContext* ctx, u32* out, const u32* in);
} NETAESOps;

typedef struct NETAESContext {
    u32 iv[4];                  // 0x000
    u32 roundKeys[60];          // 0x010
    u32 rounds : 8;             // 0x100
    u32 decryptKeysPending : 1; // the round keys still have to be changed for decryption
    const NETAESOps* ops;       // 0x104
} NETAESContext;

extern const NETAESOps lbl_805A49C8; // cipher block chaining

#define BYTE0(w) ((w) >> 24)
#define BYTE1(w) (((w) >> 16) & 0xFF)
#define BYTE2(w) (((w) >> 8) & 0xFF)
#define BYTE3(w) ((w) & 0xFF)
#define ROTL(w, n) (((w) << (n)) | ((w) >> (32 - (n))))

// One column of a full round
#define ROUND(table, a, b, c, d)      \
    (ROTL(table[BYTE0(a)], 24) ^ ROTL(table[BYTE1(b)], 16) ^ ROTL(table[BYTE2(c)], 8) ^ table[BYTE3(d)])

// One column of the last round, which has no MixColumns
#define LAST_ROUND(box, a, b, c, d) \
    ((box[BYTE0(a)] << 24) | (box[BYTE1(b)] << 16) | (box[BYTE2(c)] << 8) | box[BYTE3(d)])

// Multiplies the four bytes of a word by 2 in GF(2^8)
#define XTIME4(w) ((((w) & 0x7F7F7F7F) << 1) ^ ((((w) & 0x80808080) >> 7) * 0x1B))

static inline u32 invMixColumn(u32 w) {
    u32 w2 = XTIME4(w);
    u32 w4 = XTIME4(w2);
    u32 w9 = w ^ XTIME4(w4);
    w4 ^= ROTL(w9, 8);
    w9 ^= w4;
    w2 ^= ROTL(w9, 8);
    w9 ^= w2;
    w ^= ROTL(w9, 8);
    w9 ^= w;
    return w9;
}

void fn_8038F550(NETAESContext* ctx, u32* out, const u32* in) {
    u32 a, b, c, d, na, nb, nc, nd;
    u32 rounds;
    const u32* key;

    rounds = ctx->rounds;
    key = &ctx->roundKeys[4];
    a = in[0] ^ ctx->roundKeys[0];
    b = in[1] ^ ctx->roundKeys[1];
    c = in[2] ^ ctx->roundKeys[2];
    d = in[3] ^ ctx->roundKeys[3];

    while (--rounds != 0) {
        na = ROUND(lbl_80416000, a, b, c, d);
        nb = ROUND(lbl_80416000, b, c, d, a);
        nc = ROUND(lbl_80416000, c, d, a, b);
        nd = ROUND(lbl_80416000, d, a, b, c);
        a = na ^ key[0];
        b = nb ^ key[1];
        c = nc ^ key[2];
        d = nd ^ key[3];
        key += 4;
    }

    out[0] = key[0] ^ LAST_ROUND(lbl_80415DE0, a, b, c, d);
    out[1] = key[1] ^ LAST_ROUND(lbl_80415DE0, b, c, d, a);
    out[2] = key[2] ^ LAST_ROUND(lbl_80415DE0, c, d, a, b);
    out[3] = key[3] ^ LAST_ROUND(lbl_80415DE0, d, a, b, c);
}

void fn_8038F7C8(NETAESContext* ctx, u32* out, const u32* in) {
    u32 a, b, c, d, na, nb, nc, nd;
    u32* key = ctx->roundKeys;
    u32 rounds = ctx->rounds;

    key += rounds * 4;

    if (ctx->decryptKeysPending) {
        u32 i, j;
        for (i = 1; i < ctx->rounds; i++) {
            for (j = 0; j < 4; j++) {
                ctx->roundKeys[i * 4 + j] = invMixColumn(ctx->roundKeys[i * 4 + j]);
            }
        }
        ctx->decryptKeysPending = 0;
    }

    a = in[0] ^ key[0];
    b = in[1] ^ key[1];
    c = in[2] ^ key[2];
    d = in[3] ^ key[3];
    key -= 4;

    while (--rounds != 0) {
        na = ROUND(lbl_80416400, a, d, c, b);
        nb = ROUND(lbl_80416400, b, a, d, c);
        nc = ROUND(lbl_80416400, c, b, a, d);
        nd = ROUND(lbl_80416400, d, c, b, a);
        a = na ^ key[0];
        b = nb ^ key[1];
        c = nc ^ key[2];
        d = nd ^ key[3];
        key -= 4;
    }

    out[0] = key[0] ^ (lbl_80415EE0[BYTE0(a)] << 24) ^ (lbl_80415EE0[BYTE1(d)] << 16) ^
             (lbl_80415EE0[BYTE2(c)] << 8) ^ lbl_80415EE0[BYTE3(b)];
    out[1] = key[1] ^ (lbl_80415EE0[BYTE0(b)] << 24) ^ (lbl_80415EE0[BYTE1(a)] << 16) ^
             (lbl_80415EE0[BYTE2(d)] << 8) ^ lbl_80415EE0[BYTE3(c)];
    out[2] = key[2] ^ (lbl_80415EE0[BYTE0(c)] << 24) ^ (lbl_80415EE0[BYTE1(b)] << 16) ^
             (lbl_80415EE0[BYTE2(a)] << 8) ^ lbl_80415EE0[BYTE3(d)];
    out[3] = key[3] ^ (lbl_80415EE0[BYTE0(d)] << 24) ^ (lbl_80415EE0[BYTE1(c)] << 16) ^
             (lbl_80415EE0[BYTE2(b)] << 8) ^ lbl_80415EE0[BYTE3(a)];
}

int NETAESCreateEx(NETAESContext* ctx, const void* key, u32 keyLength, const void* iv, const NETAESOps* ops) {
    int result = 0;

    if (keyLength != 16 && keyLength != 24 && keyLength != 32) {
        OSReport(lbl_80491460);
    } else {
        u32* roundKeys;
        u32 keyWords;
        u32 i;
        u32 word;

        ctx->ops = ops;
        ctx->decryptKeysPending = 1;
        ctx->rounds = keyLength * 8 / 32 + 6;
        memcpy(ctx->iv, iv, sizeof(ctx->iv));

        roundKeys = ctx->roundKeys;
        keyWords = keyLength / 4;
        memcpy(roundKeys, key, keyLength);

        word = roundKeys[keyWords - 1];
        for (i = keyWords; i < (ctx->rounds + 1) * 4; i++) {
            u32 position = i % keyWords;
            if (position == 0) {
                word = (lbl_80415DE0[BYTE3(word)] << 8) ^ (lbl_80415DE0[BYTE2(word)] << 16) ^ (lbl_80415DE0[BYTE1(word)] << 24) ^ lbl_80415DE0[BYTE0(word)];
                word ^= lbl_80415FE0[i / keyWords - 1] << 24;
            } else if (keyWords > 6 && position == 4) {
                word = lbl_80415DE0[BYTE3(word)] ^ (lbl_80415DE0[BYTE2(word)] << 8) ^
                       (lbl_80415DE0[BYTE1(word)] << 16) ^ (lbl_80415DE0[BYTE0(word)] << 24);
            }
            word ^= roundKeys[i - keyWords];
            roundKeys[i] = word;
        }

        result = 1;
    }

    return result;
}

int fn_8038FD64(NETAESContext* ctx, const void* key, u32 keyLength, const void* iv) {
    return NETAESCreateEx(ctx, key, keyLength, iv, &lbl_805A49C8);
}

void fn_8038FD6C(NETAESContext* ctx) {}

int fn_8038FD70(NETAESContext* ctx, u32* out, const u32* in, u32 length) {
    int result = 0;
    void (*encrypt)(NETAESContext*, u32*, const u32*) = ctx->ops->encrypt;

    if (encrypt == NULL) {
        OSReport(lbl_804914A8);
    } else if (length & 0xF) {
        OSReport(lbl_804914D0);
    } else {
        while (length != 0) {
            encrypt(ctx, out, in);
            in += 4;
            out += 4;
            length -= 16;
        }
        result = 1;
    }

    return result;
}

int fn_8038FE28(NETAESContext* ctx, u32* out, const u32* in, u32 length) {
    int result = 0;
    void (*decrypt)(NETAESContext*, u32*, const u32*) = ctx->ops->decrypt;

    if (decrypt == NULL) {
        OSReport(lbl_80491500);
    } else if (length & 0xF) {
        OSReport(lbl_804914D0);
    } else {
        while (length != 0) {
            decrypt(ctx, out, in);
            in += 4;
            out += 4;
            length -= 16;
        }
        result = 1;
    }

    return result;
}

// Cipher block chaining: the previous encrypted block is mixed into each plain one.
void fn_8038FEE0(NETAESContext* ctx, u32* out, const u32* in) {
    u32 block[4];

    block[0] = in[0] ^ ctx->iv[0];
    block[1] = in[1] ^ ctx->iv[1];
    block[2] = in[2] ^ ctx->iv[2];
    block[3] = in[3] ^ ctx->iv[3];

    fn_8038F550(ctx, out, block);

    ctx->iv[0] = out[0];
    ctx->iv[1] = out[1];
    ctx->iv[2] = out[2];
    ctx->iv[3] = out[3];
}

void fn_8038FF7C(NETAESContext* ctx, u32* out, const u32* in) {
    u32 iv0, iv1, iv2, iv3;

    iv0 = ctx->iv[0];
    ctx->iv[0] = in[0];
    iv1 = ctx->iv[1];
    ctx->iv[1] = in[1];
    iv2 = ctx->iv[2];
    ctx->iv[2] = in[2];
    iv3 = ctx->iv[3];
    ctx->iv[3] = in[3];

    fn_8038F7C8(ctx, out, in);

    out[0] ^= iv0;
    out[1] ^= iv1;
    out[2] ^= iv2;
    out[3] ^= iv3;
}

extern void NCDiGetWirelessMacAddress(void);

// TODO: clean up, give variables real names
void NETGetWirelessMacAddress(void) {
    NCDiGetWirelessMacAddress();
}


extern int IOS_Open(const char *, int);

int NETLockCrypto(void) {
    if (lbl_8059FC38 < 0) {
        lbl_8059FC38 = IOS_Open("/dev/es", 0);
        if (lbl_8059FC38 < 0) {
            OSReport("%s: %s(%d): %s failed\n", "crypto.c", 0x86, __func__);
            OSReport("ret = %d\n", lbl_8059FC38);
            OSReport("\n");
        }
    }
    return lbl_8059FC38 >= 0;
}

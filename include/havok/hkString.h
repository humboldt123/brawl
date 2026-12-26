#pragma once

#include <havok/hkBase.h>
#include <stdarg.h>

struct hkString {
    // Reference counted string header; character data follows at +0x0C.
    struct Rep {
        int m_length;   // 0x00
        int m_capacity; // 0x04
        int unk8;       // 0x08

        static void freeMemory(Rep* rep);
        static Rep* create(int length);
    };

    char* m_string; // points at Rep + 0x0C

#ifdef HK_STRING_INLINE_CTOR // opt-in: both are inlined into ph2ndaryContainer's constructor
    hkString(const char* s);
    ~hkString();
#endif

    static char toLower(char c);
    static int vsnprintf(char* buf, int len, const char* fmt, va_list args);
    static int snprintf(char* buf, int len, const char* fmt, ...);
    static int sprintf(char* buf, const char* fmt, ...);
    static int strCmp(const char* a, const char* b);
    static int strCasecmp(const char* a, const char* b);
    static int strLen(const char* s);
    static void* memCpy(void* dst, const void* src, int nbytes);
    static void memCpy16(void* dst, const void* src, int numBlocks);
    static void* memMove(void* dst, const void* src, int nbytes);
    static void* memSet(void* dst, int value, int nbytes);

    hkBool beginsWith(const char* prefix) const;
};

#ifdef HK_STRING_INLINE_CTOR
extern hkString::Rep lbl_80532470; // HYPOTHESIS: the shared representation of a null string (bss)

// Copies s into a new representation; a null s shares the empty one.
inline hkString::hkString(const char* s) {
    if (s) {
        int length = strLen(s);
        m_string = (char*)(Rep::create(length) + 1);
        memCpy(m_string, s, length + 1);
    } else {
        m_string = (char*)(&lbl_80532470 + 1);
        lbl_80532470.unk8++;
    }
}

inline hkString::~hkString() {
    Rep* rep = (Rep*)m_string - 1;
    if (--rep->unk8 < 0) {
        Rep::freeMemory(rep);
    }
}
#endif

#pragma once

// Local shadow of the header of the shared headers (this directory comes first in the include paths): it adds
// Message::appendSubstr, which the menus call to build texts letter by letter.

#include <StaticAssert.h>
#include <types.h>
#include <ms/ms_resfont.h>
#include <ms/ms_text_writer_base.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <memory.h>

class Message : public ms::TextWriterBase<char> {
public:

    Message(u32, HeapType heapType);
    virtual ~Message();

    char _164[316];

    bool allocMsgBuf(u32 msgSizes, u32 numMsgs, HeapType heapType);
    bool attachMsgBuf(u32 index, nw4r::g3d::ScnMdlSimple* sceneModel, const char* nodeName, u8, int, float);
    bool changeMsgBuf(int index);
    void clearMsgBuf();
    void printMsgBuf(FontData::FONT_RESOURCE fontId);
    void setWindow(float, float, float, float);
    void setCallProjection(u8 p1);
    void setDrawFlag(u32 p1, u32 p2);
    void setFace(u8);
    void setFixedWidth(float);
    void setColor(int);
    void setColor2(int);                            // the second (gradient) color; added for ifVsResultTask
    void setWidthModeAuto(u8);                      // added for ifVsResultTask
    void write(const void* data, int size);         // writes the bytes of a text (added for ifVsResultTask)
    void writeIndexData(void* msgbin, u32 index);   // writes a text of a message file (added for ifVsResultTask)
    void setBufField34(int index, int value);       // HYPOTHESIS: a setting of one text buffer (menus pass 7)
    void setScale(float);
    void setScale(float, float);
    void setCursorX(float);
    void setCursorY(float);
    void printf(const char* format, ...);
    void writeString(const char* str);

    static u32 utf8to16(wchar_t* dst, const char* src);
    static u32 utf16to8(char* dst, const wchar_t* src);
    static int writeTagClear(char* dst);
    static char* fullToHalf(char* dst, const char* src);
    static int halfToFull(char* dst, const char* src);
    // Adds count letters of src (from letter skip on) at the end of dst.
    static bool appendSubstr(char* dst, const char* src, int skip, int count);
    static void getPrintIndexData(void* msgbin, u32 index, char** outStr, u32* outLen);
    static void drawBoxLine(s32 p1, s32 p2, s32 p3, float f1, float f2, float f3, float f4, float f5);
    // Copies src without its tags (len bytes) to dst and returns the length of the copy.
    static int stripTags(const u8* src, int len, int unused, u8* dst);


};
static_assert(sizeof(Message) == 480, "Class is wrong size!");

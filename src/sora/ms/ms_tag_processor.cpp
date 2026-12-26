#define MS_TAG_PROCESSOR_RUBY // the members of msTagProcessor that follow the saved font stack

#include <ms/ms_tag_processor.h>
#include <ms/ms_text_writer_base.h>
#include <nw4r/ut/ut_algorithm.h>
#include <revolution/GX.h>
#include <sora/ms_message.h>
#include <string.h>
#include <types.h>

msTagProcessor::msTagProcessor() { }

// A fresh stack entry is opaque white.
msTagProcessor::tagStack::tagStack() : m_color(0xFFFFFFFF) { }

msTagProcessor::tagStack::~tagStack() { }

msTagProcessor::~msTagProcessor() { }

int msTagProcessor::strlenUtf8(const char* str, int len) {
    int count = 0;
    const char* end = str + len;
    while (str < end) {
        u8 c = *str;
        if ((c & 0x80) == 0) {
            if (static_cast<s8>(c) == 0) {
                break;
            }
            count++;
            str += 1;
        } else if ((c & 0xE0) == 0xC0) {
            count++;
            str += 2;
        } else if ((c & 0xF0) == 0xE0) {
            count++;
            str += 3;
        }
    }
    return count;
}

int MsgParseChar(const u8* p, int* kind, u8* out, int* count) {
    const u8* cur = p;
    int numChars = 0;

    u8 c;
    while (static_cast<s8>(c = *reinterpret_cast<const s8*>(cur)) != 0) {
        if (*cur < ' ') {
            // Control commands: the operand sizes are those of the Message put* writers (ms_message.cpp).
            switch (static_cast<s8>(c)) {
            case '\n':
                cur += 1;
                if (kind == NULL) {
                    continue;
                }
                *kind = 2;
                goto done;
            case 0x10:
                cur += 3;
                break;
            case 0x02:
                cur += 2;
                break;
            case 0x0B:
                cur = cur + cur[1] + 3 + cur[2];
                break;
            case 0x1D:
                cur += 2;
                break;
            case 0x1C:
                cur += 3;
                break;
            case 0x12:
                cur += 2;
                break;
            case 0x13:
                cur += 1;
                break;
            case 0x11:
                cur += 5;
                break;
            case 0x07:
                cur += 2;
                break;
            case 0x08:
                cur += 2;
                break;
            case 0x04:
            case 0x0C:
                cur += 5;
                break;
            case 0x03:
                cur += 3;
                break;
            case 0x1B:
                cur += 2;
                break;
            case 0x0D:
                cur += 3;
                break;
            case 0x0E:
                cur += 2;
                break;
            case 0x0F:
                cur += 3;
                break;
            case 0x14: {
                // One halfword per set flag bit.
                u8 flags = cur[1];
                cur += 2;
                if (flags & 1) {
                    cur += 2;
                }
                if (flags & 2) {
                    cur += 2;
                }
                if (flags & 4) {
                    cur += 2;
                }
                break;
            }
            case 0x16: {
                // One word per set flag bit.
                u8 flags = cur[1];
                cur += 2;
                if (flags & 1) {
                    cur += 4;
                }
                if (flags & 2) {
                    cur += 4;
                }
                if (flags & 4) {
                    cur += 4;
                }
                break;
            }
            default:
                // Commands the caller interprets itself (window, color, projection, ...) end the walk.
                goto done;
            }
        } else {
            numChars++;
            if (kind != NULL) {
                *kind = 1;
                u8 lead = *cur;
                if ((lead & 0x80) == 0) {
                    out[0] = lead;
                    if (cur[0] == '.' && cur[1] == '.' && cur[2] == '.' && cur[3] == '.') {
                        cur += 4;
                        out[3] = '.';
                        out[2] = '.';
                        out[1] = '.';
                    } else {
                        cur += 1;
                        out[1] = 0;
                    }
                } else if ((lead & 0xE0) == 0xC0) {
                    out[0] = lead;
                    out[1] = cur[1];
                    cur += 2;
                    out[2] = 0;
                } else if ((lead & 0xF0) == 0xE0) {
                    out[0] = lead;
                    out[1] = cur[1];
                    out[2] = cur[2];
                    cur += 3;
                    out[3] = 0;
                }
                goto done;
            }

            if ((c & 0x80) == 0) {
                cur += 1;
            } else if ((c & 0xE0) == 0xC0) {
                cur += 2;
            } else if ((c & 0xF0) == 0xE0) {
                cur += 3;
            }
        }
    }

done:
    if (count != NULL) {
        *count = numChars;
    }
    return cur - p;
}

bool msTagProcessor::pushFontTag(ContextType* pCtx, u8 flags) {
    if (m_stackCount >= 8) {
        m_stackCount = 7;
        for (int i = 1; i < 8; i++) {
            m_stack[i - 1] = m_stack[i];
        }
    }

    tagStack* entry = &m_stack[m_stackCount];
    ms::TextWriterBase<char>* writer = pCtx->writer;
    entry->m_flags = flags;
    if (flags & 2) {
        entry->m_color = writer->GetTextColor();
    }
    if (flags & 1) {
        entry->m_scaleH = writer->GetScaleH();
        entry->m_scaleV = writer->GetScaleV();
    }
    if (flags & 0x80) {
        unk4 = 1;
    }
    m_stackCount++;
    return true;
}

bool msTagProcessor::popFontTag(ContextType* pCtx) {
    if (m_stackCount < 1) {
        return false;
    }
    m_stackCount--;
    if (unk4 != 0) {
        return true;
    }

    tagStack* entry = &m_stack[m_stackCount];
    ms::TextWriterBase<char>* writer = pCtx->writer;
    u8 flags = entry->m_flags;
    if (flags & 2) {
        writer->SetTextColor(entry->m_color);
    }
    if (flags & 1) {
        writer->SetScale(entry->m_scaleH, entry->m_scaleV);
        if (pCtx->writer->IsWidthFixed()) {
            pCtx->writer->SetFixedWidth(32.0f * entry->m_scaleH);
        }
    }
    return true;
}

u8* floatToShortBytes(u8* out, float f) {
    union {
        s16 value;
        u8 bytes[2];
    } u;

    u.value = f;
    out[0] = u.bytes[0];
    out[1] = u.bytes[1];
    return out;
}

u8* floatToBytes(u8* out, float f) {
    union {
        float value;
        u8 bytes[4];
    } u;

    u.value = f;
    out[0] = u.bytes[0];
    out[1] = u.bytes[1];
    out[2] = u.bytes[2];
    out[3] = u.bytes[3];
    return out;
}

msTagProcessor::Operation msTagProcessor::Process(u16 ch, ContextType* pCtx) {
    switch (ch) {
    case 0x10:
        pCtx->str += 2;
        return OPERATION_DEFAULT;

    case 0x02: {
        ms::TextWriterBase<char>* writer = pCtx->writer;
        SetFontResource(writer, static_cast<u8>(pCtx->str[0]));
        pCtx->str += 1;
        writer->SetupGX();
        return OPERATION_DEFAULT;
    }

    case 0x0B: {
        // Small text above other text: the lengths of both, then their characters.
        if (unk120 == 0) {
            pCtx->str = pCtx->str + 2 + static_cast<u8>(pCtx->str[0]) + static_cast<u8>(pCtx->str[1]);
            return OPERATION_CHAR_SPACE;
        }

        int len;
        const char* ruby;
        ms::TextWriterBase<char>* writer = pCtx->writer;
        if (!(pCtx->flags & ContextType::FLAGS_CHARSPACE)) {
            writer->MoveCursorX(writer->GetCharSpace());
        }
        f32 baseY = writer->GetCursorY();
        if ((writer->mDrawFlag & ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V) ==
            ms::TextWriterBase<char>::DRAWFLAG_ALIGN_V_CENTER) {
            writer->MoveCursorY((writer->m_rect.bottom - writer->m_rect.top - pCtx->textHeight) / 2.0f);
        }
        if ((writer->mDrawFlag & ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V) ==
            ms::TextWriterBase<char>::DRAWFLAG_ALIGN_V_TOP) {
            writer->MoveCursorY(writer->m_rect.bottom - writer->m_rect.top - pCtx->textHeight);
        }

        const char* str = pCtx->str;
        int rubyLen = static_cast<u8>(str[0]);
        len = static_cast<u8>(str[1]);
        ruby = str + 2;
        const char* text = ruby + rubyLen;
        nw4r::ut::Color color = writer->GetTextColor();
        u32 drawFlag = writer->GetDrawFlag();
        f32 x = writer->GetCursorX();
        f32 y = writer->GetCursorY();

        ms::TextWriterBase<char> rubyWriter(*writer);
        rubyWriter.SetDrawFlag(ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V);
        rubyWriter.SetCharSpace(0.0f);
        rubyWriter.SetLineSpace(0.0f);
        rubyWriter.SetScale(unk114 * rubyWriter.GetScaleH(), unk114 * rubyWriter.GetScaleV());
        rubyWriter.EnableFixedWidth(false);

        f32 width = writer->CalcStringWidth(text, len);
        f32 space = width - rubyWriter.CalcStringWidth(ruby, rubyLen);
        if (space > 0.0f) {
            int num = strlenUtf8(ruby, rubyLen);
            f32 charSpace = space / num;
            f32 scale = writer->m_unknownFontWidthModifier;
            charSpace *= scale;
            x += charSpace / 2.0f;
            rubyWriter.SetCharSpace(charSpace);
        }
        f32 rubyY = y - unk118 * (writer->GetFontAscent() + rubyWriter.GetFontDescent());
        rubyWriter.SetTextColor(unk110);
        rubyWriter.SetCursor(x, rubyY);
        rubyWriter._84 = (unk11C >> 1) & 1;
        rubyWriter.Print(ruby, rubyLen);

        if (space < 0.0f) {
            f32 scale = writer->m_unknownFontWidthModifier;
            writer->MoveCursorX(-space / 2.0f * scale);
        }
        writer->SetDrawFlag(ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V);
        writer->Print(text, len);
        writer->SetDrawFlag(drawFlag);
        writer->SetTextColor(color);
        if (space < 0.0f) {
            f32 scale = writer->m_unknownFontWidthModifier;
            writer->MoveCursorX(-space / 2.0f * scale);
        }
        pCtx->str = text + len;
        writer->SetCursorY(baseY);
        return OPERATION_CHAR_SPACE;
    }

    case 0x1D:
        unk114 = static_cast<u8>(pCtx->str[0]) / 64.0f;
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x1C:
        unk118 = (static_cast<u8>(pCtx->str[1]) + (static_cast<u8>(pCtx->str[0]) << 8)) / 256.0f;
        pCtx->str += 2;
        return OPERATION_DEFAULT;

    case 0x12:
        pushFontTag(pCtx, pCtx->str[0]);
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x13:
        popFontTag(pCtx);
        return OPERATION_DEFAULT;

    case 0x11: {
        const char* str = pCtx->str;
        u8 width = str[0];
        u32 color = (static_cast<u8>(str[1]) << 24) + (static_cast<u8>(str[2]) << 16) + (static_cast<u8>(str[3]) << 8) + 0xFF;
        pCtx->writer->SetEdge(width / 32.0f, color);
        pCtx->str += 4;
        return OPERATION_DEFAULT;
    }

    case 0x07:
        unk11C = static_cast<u8>(pCtx->str[0]);
        pCtx->writer->_84 = unk11C & 1;
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x08:
        GXSetCullMode(static_cast<GXCullMode>(pCtx->str[0] & 3));
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x03: {
        u16 space = static_cast<u8>(pCtx->str[1]) + (static_cast<u8>(pCtx->str[0]) << 8);
        pCtx->writer->SetCharSpace(space / 256.0f);
        pCtx->str += 2;
        return OPERATION_DEFAULT;
    }

    case 0x0C: {
        GXColor color = *(const GXColor*)pCtx->str;
        pCtx->writer->SetTextColor(color);
        pCtx->str += 4;
        return OPERATION_DEFAULT;
    }

    case 0x04: {
        GXColor color = *(const GXColor*)pCtx->str;
        unk110 = color;
        pCtx->str += 4;
        return OPERATION_DEFAULT;
    }

    case 0x1B:
        pCtx->writer->SetAlpha(pCtx->str[0]);
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x0D: {
        f32 scaleH = static_cast<u8>(pCtx->str[0]) / 64.0f;
        f32 scaleV = static_cast<u8>(pCtx->str[1]) / 64.0f;
        pCtx->writer->SetScale(scaleH, scaleV);
        if (pCtx->writer->IsWidthFixed()) {
            pCtx->writer->SetFixedWidth(32.0f * scaleH);
        }
        pCtx->str += 2;
        return OPERATION_DEFAULT;
    }

    case 0x0E:
        pCtx->writer->SetLineHeight(static_cast<u8>(pCtx->str[0]));
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x0F: {
        // A negative width turns the fixed width off.
        s16 width = static_cast<u8>(pCtx->str[0]) << 8;
        width += static_cast<u8>(pCtx->str[1]);
        pCtx->writer->EnableFixedWidth(width >= 0);
        pCtx->writer->SetFixedWidth(width / 256.0f);
        pCtx->str += 2;
        return OPERATION_DEFAULT;
    }

    case 0x14: {
        // Cursor position, one halfword per set flag bit.
        ms::TextWriterBase<char>* writer = pCtx->writer;
        const char* str = pCtx->str;
        u8 flags = *str++;
        if (flags & 1) {
            s16 x = static_cast<u8>(str[1]) + (static_cast<u8>(str[0]) << 8);
            str += 2;
            writer->SetCursorX(x);
        }
        if (flags & 2) {
            s16 y = static_cast<u8>(str[1]) + (static_cast<u8>(str[0]) << 8);
            str += 2;
            writer->SetCursorY(y);
        }
        if (flags & 4) {
            s16 z = static_cast<u8>(str[1]) + (static_cast<u8>(str[0]) << 8);
            str += 2;
            writer->SetCursorZ(z);
        }
        pCtx->str = str;
        return OPERATION_DEFAULT;
    }

    case 0x16: {
        // Cursor position, one float per set flag bit.
        const char* str = pCtx->str;
        u8 flags = *str++;
        // MATCH-ONLY: the unaligned floats are copied byte by byte into temporaries.
        struct Bytes {
            u8 b[4];
        };
        if (flags & 1) {
            const Bytes& x = Bytes(*(const Bytes*)str);
            str += 4;
            pCtx->writer->SetCursorX(*(const f32*)&x);
        }
        if (flags & 2) {
            const Bytes& y = Bytes(*(const Bytes*)str);
            str += 4;
            pCtx->writer->SetCursorY(*(const f32*)&y);
        }
        if (flags & 4) {
            const Bytes& z = Bytes(*(const Bytes*)str);
            str += 4;
            pCtx->writer->SetCursorZ(*(const f32*)&z);
        }
        pCtx->str = str;
        return OPERATION_DEFAULT;
    }
    }

    return ms::TagProcessorBase<char>::Process(ch, pCtx);
}

msTagProcessor::Operation msTagProcessor::CalcRect(nw4r::ut::Rect* pRect, u16 ch, ContextType* pCtx) {
    switch (ch) {
    case 0x10:
        pCtx->str += 2;
        return OPERATION_DEFAULT;

    case 0x02:
        SetFontResource(pCtx->writer, static_cast<u8>(pCtx->str[0]));
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x0B: {
        if (unk120 == 0) {
            pCtx->str = pCtx->str + 2 + static_cast<u8>(pCtx->str[0]) + static_cast<u8>(pCtx->str[1]);
            return OPERATION_CHAR_SPACE;
        }

        int len;
        const char* ruby;
        ms::TextWriterBase<char>* writer = pCtx->writer;
        if (!(pCtx->flags & ContextType::FLAGS_CHARSPACE)) {
            writer->MoveCursorX(writer->GetCharSpace());
        }
        f32 baseY = writer->GetCursorY();
        if ((writer->mDrawFlag & ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V) ==
            ms::TextWriterBase<char>::DRAWFLAG_ALIGN_V_CENTER) {
            writer->MoveCursorY((writer->m_rect.bottom - writer->m_rect.top - pCtx->textHeight) / 2.0f);
        }
        if ((writer->mDrawFlag & ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V) ==
            ms::TextWriterBase<char>::DRAWFLAG_ALIGN_V_TOP) {
            writer->MoveCursorY(writer->m_rect.bottom - writer->m_rect.top - pCtx->textHeight);
        }

        const char* str = pCtx->str;
        int rubyLen = static_cast<u8>(str[0]);
        len = static_cast<u8>(str[1]);
        ruby = str + 2;
        const char* text = ruby + rubyLen;
        u32 drawFlag = writer->GetDrawFlag();

        ms::TextWriterBase<char> rubyWriter(*writer);
        rubyWriter.SetDrawFlag(ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V);
        rubyWriter.SetCharSpace(0.0f);
        rubyWriter.SetLineSpace(0.0f);
        rubyWriter.SetScale(unk114 * rubyWriter.GetScaleH(), unk114 * rubyWriter.GetScaleV());
        rubyWriter.EnableFixedWidth(false);

        f32 textWidth = writer->CalcStringWidth(text, len);
        f32 rubyWidth = rubyWriter.CalcStringWidth(ruby, rubyLen);
        writer->SetDrawFlag(ms::TextWriterBase<char>::DRAWFLAG_MASK_ALIGN_V);
        writer->SetDrawFlag(drawFlag);
        writer->SetCursorY(baseY);

        u32 charSpace = (pCtx->flags & ContextType::FLAGS_CHARSPACE) ^ 1;
        f32 width = nw4r::ut::Max(textWidth, rubyWidth);
        width += charSpace ? writer->GetCharSpace() : 0.0f;
        writer->MoveCursorX(width);
        pRect->right = pRect->left + width;

        pRect->top = -(1.4f * rubyWriter.GetFontAscent() + (unk118 * (writer->GetFontAscent() + rubyWriter.GetFontDescent()) - writer->GetFontHeight()));
        pRect->bottom = writer->GetFontHeight();
        pCtx->str = text + len;
        return OPERATION_CHAR_SPACE;
    }

    case 0x1D:
        unk114 = static_cast<u8>(pCtx->str[0]) / 64.0f;
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x1C:
        unk118 = (static_cast<u8>(pCtx->str[1]) + (static_cast<u8>(pCtx->str[0]) << 8)) / 256.0f;
        pCtx->str += 2;
        return OPERATION_DEFAULT;

    case 0x12:
        pushFontTag(pCtx, pCtx->str[0]);
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x13:
        popFontTag(pCtx);
        return OPERATION_DEFAULT;

    case 0x11:
        pCtx->str += 4;
        return OPERATION_DEFAULT;

    case 0x07:
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x08:
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x04:
    case 0x0C:
        pCtx->str += 4;
        return OPERATION_DEFAULT;

    case 0x03: {
        u16 space = static_cast<u8>(pCtx->str[1]) + (static_cast<u8>(pCtx->str[0]) << 8);
        pCtx->writer->SetCharSpace(space / 256.0f);
        pCtx->str += 2;
        return OPERATION_DEFAULT;
    }

    case 0x1B:
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x0D: {
        f32 scaleH = static_cast<u8>(pCtx->str[0]) / 64.0f;
        f32 scaleV = static_cast<u8>(pCtx->str[1]) / 64.0f;
        pCtx->writer->SetScale(scaleH, scaleV);
        if (pCtx->writer->IsWidthFixed()) {
            pCtx->writer->SetFixedWidth(32.0f * scaleH);
        }
        pCtx->str += 2;
        return OPERATION_DEFAULT;
    }

    case 0x0E:
        pCtx->writer->SetLineHeight(static_cast<u8>(pCtx->str[0]));
        pCtx->str += 1;
        return OPERATION_DEFAULT;

    case 0x0F: {
        s16 width = static_cast<u8>(pCtx->str[0]) << 8;
        width += static_cast<u8>(pCtx->str[1]);
        pCtx->writer->EnableFixedWidth(width >= 0);
        pCtx->writer->SetFixedWidth(width / 256.0f);
        pCtx->str += 2;
        return OPERATION_DEFAULT;
    }

    case 0x14: {
        const char* str = pCtx->str;
        u8 flags = *str++;
        if (flags & 1) {
            str += 2;
        }
        if (flags & 2) {
            str += 2;
        }
        if (flags & 4) {
            str += 2;
        }
        pCtx->str = str;
        return OPERATION_DEFAULT;
    }

    case 0x16: {
        const char* str = pCtx->str;
        u8 flags = *str++;
        if (flags & 1) {
            str += 4;
        }
        if (flags & 2) {
            str += 4;
        }
        if (flags & 4) {
            str += 4;
        }
        pCtx->str = str;
        return OPERATION_DEFAULT;
    }
    }

    return ms::TagProcessorBase<char>::CalcRect(pRect, ch, pCtx);
}

void msTagProcessor::saveEnv(ContextType* pCtx) {
    m_savedStackCount = m_stackCount;
    memcpy(m_savedStack, m_stack, m_stackCount * sizeof(tagStack));
}

void msTagProcessor::restoreEnv(ContextType* pCtx) {
    m_stackCount = m_savedStackCount;
    memcpy(m_stack, m_savedStack, m_stackCount * sizeof(tagStack));
}

namespace ms {

template <typename T>
void TagProcessorBase<T>::ProcessTab(ContextType* pCtx) {
    TextWriterBase<T>& rWriter = *pCtx->writer;

    int tabWidth = rWriter.GetTabWidth();
    if (tabWidth <= 0) {
        return;
    }

    f32 charWidth = rWriter.IsWidthFixed() ? rWriter.GetFixedWidth() : rWriter.GetFontWidth();

    f32 dx = rWriter.GetCursorX() - pCtx->x;
    f32 tabPixel = tabWidth * charWidth;
    int numTab = static_cast<int>(dx / tabPixel) + 1;
    f32 x = pCtx->x + (tabPixel * numTab);

    rWriter.SetCursorX(x);
}

template <typename T>
void TagProcessorBase<T>::ProcessLinefeed(ContextType* pCtx) {
    TextWriterBase<T>& rWriter = *pCtx->writer;

    f32 x = pCtx->x;
    f32 y = rWriter.GetCursorY() + rWriter.GetLineHeight();

    rWriter.SetCursor(x, y);
}

template <typename T>
typename TagProcessorBase<T>::Operation TagProcessorBase<T>::Process(u16 ch, ContextType* pCtx) {
    switch (ch) {
    case '\n':
        ProcessLinefeed(pCtx);
        return OPERATION_NEXT_LINE;

    case '\t':
        ProcessTab(pCtx);
        return OPERATION_NO_CHAR_SPACE;
    }

    return OPERATION_DEFAULT;
}

template <typename T>
typename TagProcessorBase<T>::Operation TagProcessorBase<T>::CalcRect(nw4r::ut::Rect* pRect, u16 ch, ContextType* pCtx) {
    switch (ch) {
    case '\n': {
        const TextWriterBase<T>& rWriter = *pCtx->writer;
        pRect->right = rWriter.GetCursorX();
        pRect->top = rWriter.GetCursorY();
        ProcessLinefeed(pCtx);
        pRect->left = rWriter.GetCursorX();
        pRect->bottom = rWriter.GetCursorY() + pCtx->writer->GetFontHeight();
        pRect->Normalize();
        return OPERATION_NEXT_LINE;
    }

    case '\t': {
        const TextWriterBase<T>& rWriter = *pCtx->writer;
        pRect->left = rWriter.GetCursorX();
        ProcessTab(pCtx);
        pRect->right = rWriter.GetCursorX();
        pRect->top = rWriter.GetCursorY();
        const nw4r::ut::Rect& rRect = *pRect;
        pRect->bottom = rRect.top + rWriter.GetFontHeight();
        pRect->Normalize();
        return OPERATION_NO_CHAR_SPACE;
    }
    }

    return OPERATION_DEFAULT;
}

template <typename T>
TagProcessorBase<T>::TagProcessorBase() { }

template <typename T>
TagProcessorBase<T>::~TagProcessorBase() { }

template <typename T>
void TagProcessorBase<T>::saveEnv(ContextType* pCtx) {}

template <typename T>
void TagProcessorBase<T>::restoreEnv(ContextType* pCtx) {}

template TagProcessorBase<char>::TagProcessorBase();
template TagProcessorBase<char>::~TagProcessorBase();
template TagProcessorBase<char>::Operation TagProcessorBase<char>::Process(u16, ContextType*);
template TagProcessorBase<char>::Operation TagProcessorBase<char>::CalcRect(nw4r::ut::Rect*, u16, ContextType*);
template void TagProcessorBase<char>::saveEnv(ContextType*);
template void TagProcessorBase<char>::restoreEnv(ContextType*);

} // namespace ms

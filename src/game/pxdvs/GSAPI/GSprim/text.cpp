extern "C" {
#include <libc/stdio.h>
}
#include <game/pxdvs/GSAPI/GSprim/GSprim.hpp>
#include <libc/string.h>
#include <dolphin/gx/GXVert.h>
#include "lineFont.inc"



static f32 _primTextXpel = 6.0f;
static f32 _primTextYpel = 6.0f;
static GXColor _primTextColor = {0xFF, 0xFF, 0xFF, 0xFF};

static u32 _primRenderBuf(f32, f32, char*, unsigned long, bool);
static const LineGlyph* _primChar2Ptr(char);
static inline void textState() {
    if (primData.lineState != 2) {
        GSprimLayer()->setLineWidth((s32)(6.0f * primData.textWidth), 0);
        primData.lineState = 2;
    }
}
extern "C" void GSprimWriteStr(f32 x, f32 y, const char* format, ...) {
    static char buf[256];
    va_list args;
    va_start(args, format);
    vsprintf(buf, format, args);
    va_end(args);
    u32 length = strlen(buf);
    textState();
    primData.layer->setRenderStateAndSelect(GSgfxVFGetPredef(2));
    GSprimLayer()->primitive = 0xa8;
    u32 count = _primRenderBuf(x, y, buf, length, false);
    GSprimLayer()->beginSurface(count * 2);
    _primRenderBuf(x, y, buf, length, true);
    GSprimLayer()->endSurface();
}
extern "C" void GSprimWriteChar(f32 x, f32 y, char character) {
    textState();
    primData.layer->setRenderStateAndSelect(GSgfxVFGetPredef(2));
    GSprimLayer()->primitive = 0xa8;
    u32 count = _primRenderBuf(x, y, &character, 1, false);
    GSprimLayer()->beginSurface(count * 2);
    _primRenderBuf(x, y, &character, 1, true);
    GSprimLayer()->endSurface();
}
extern "C" void GSprimSetTextWidth(f32 width) {
    primData.textWidth = width;
    primData.lineState = 0;
}

extern "C" void GSprimSetTextColor(const u8* color) {
    _primTextColor.r = color[0];
    _primTextColor.g = color[1];
    _primTextColor.b = color[2];
    _primTextColor.a = color[3];
}

extern "C" void GSprimSetTextSize(f32 x, f32 y) {
    _primTextXpel = x;
    _primTextYpel = y;
}

static inline u8 _primHexDigit(char d)
{
    switch (d) {
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
        return d - '0';
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
        return d - ('a' - 10);
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        return d - ('A' - 10);
    default:
        return 0;
    }
}

static u32 _primRenderBuf(f32 x, f32 y, char *str, unsigned long len, bool emit)
{
    u32 total = 0;
    char *p = str;
    GXColor color;
    int count;

    while (len-- > 0) {
        char c = *p;
        switch (c) {
        case '\r':
        case '\n':
            break;
        case '|':
            if (emit == 1) {
                u8 hi, lo;
                hi = _primHexDigit(p[1]);
                lo = _primHexDigit(p[2]);
                _primTextColor.r = (hi << 4) | lo;
                hi = _primHexDigit(p[3]);
                lo = _primHexDigit(p[4]);
                _primTextColor.g = (hi << 4) | lo;
                hi = _primHexDigit(p[5]);
                lo = _primHexDigit(p[6]);
                _primTextColor.b = (hi << 4) | lo;
            }
            len -= 6;
            p += 6;
            break;
        default: {
            const LineGlyph* glyph = _primChar2Ptr(c);
            const LineStroke* rec = glyph->strokes;
            count = glyph->count;
            total += count;
            if (emit == 1) {
                f32 xpel = _primTextXpel;
                f32 ypel = _primTextYpel;
                color = _primTextColor;
                while (count-- != 0) {
                    GSvec2 v0, v1;
                    f32 sx, sy;
                    sx = 0.11f * (rec->first >> 4);
                    sy = 0.11f * (rec->first & 15);
                    v0.x = x + sx * xpel;
                    v0.y = y + sy * ypel;
                    sx = 0.11f * (rec->second >> 4);
                    sy = 0.11f * (rec->second & 15);
                    v1.x = x + sx * xpel;
                    v1.y = y + sy * ypel;
                    ++rec;
                    GXWGFifo.f32 = v0.x;
                    GXWGFifo.f32 = v0.y;
                    GXWGFifo.u8 = color.r;
                    GXWGFifo.u8 = color.g;
                    GXWGFifo.u8 = color.b;
                    GXWGFifo.u8 = color.a;
                    GXWGFifo.f32 = v1.x;
                    GXWGFifo.f32 = v1.y;
                    GXWGFifo.u8 = color.r;
                    GXWGFifo.u8 = color.g;
                    GXWGFifo.u8 = color.b;
                    GXWGFifo.u8 = color.a;
                }
            }
        case ' ':
            x += _primTextXpel;
            break;
        }
        }
        p++;
    }
    return total;
}

static const LineGlyph* _primChar2Ptr(char c) {
    s32 index;
    if (c >= '0' && c <= '9') index = c - '0';
    else if (c >= 'A' && c <= 'Z') index = c - 'A' + 10;
    else if (c >= 'a' && c <= 'z') index = c - 'a' + 10;
    else switch (c) {
    case '-': index = 36; break;
    case '_': index = 37; break;
    case '~': index = 38; break;
    case '>': index = 39; break;
    case '/': index = 40; break;
    case '(': index = 41; break;
    case ')': index = 42; break;
    case ',': index = 43; break;
    case '<': index = 44; break;
    case '+': index = 45; break;
    case '$': index = 46; break;
    case '.': index = 47; break;
    case ':': index = 48; break;
    case '[': index = 49; break;
    case ']': index = 50; break;
    case '=': index = 51; break;
    case '#': index = 52; break;
    case '!': index = 53; break;
    case 0x27: index = 54; break;
    case '"': index = 55; break;
    default: index = 37; break;
    }
    return &_primLineFont[index];
}

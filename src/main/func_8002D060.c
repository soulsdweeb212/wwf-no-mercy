#include "common.h"

/* identical to func_80019790 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Emit the scroll/position command for a UI object: if it has an override
 * (f48) just emit one command; otherwise wrap the fractional offset into
 * [0,1), advance the pixel scroll and emit a scaled scroll command whose
 * payload uses the object's physical address. */
typedef struct {
    u8 pad0[0x40];
    void *f40;
    f32 f44;
    s32 f48;
    f32 f4C;
    u32 f50;
} Nw2Obj19790;

extern f64 D_80056000;

void *func_8002C940(void *, s16 *, s32, void *);
u32 func_80034AE0(void *);

void *func_8002D060(Nw2Obj19790 *obj, u16 *value, void *cmd) {
    s16 cmdBits;
    f32 frac;
    f32 scroll;
    s32 scrollPixels;
    u16 fracBits;
    u32 physAddr;

    cmdBits = 0x170;
    if (obj->f48 != 0) {
        s32 *g;
        cmd = func_8002C940(obj, &cmdBits, 0xB8, cmd);
        g = (s32 *)cmd;
        cmd = (u8 *)cmd + 8;
        g[0] = (cmdBits & 0xFFFFFF) | 0x0A000000;
        g[1] = (*value << 16) | 0x170;
    } else {
        s32 *g;
        if (D_80056000 < (f64)obj->f44) {
            obj->f44 = 1.99996f;
        }
        frac = (f32)(s32)(obj->f44 * 32768.0f) / 32768.0f;
        scroll = obj->f4C + frac * 184.0f;
        scrollPixels = (s32)scroll;
        obj->f44 = frac;
        obj->f4C = scroll - (f32)scrollPixels;
        cmd = func_8002C940(obj, &cmdBits, scrollPixels, cmd);
        fracBits = (s32)(obj->f44 * 32768.0f) & 0xFFFF;
        physAddr = func_80034AE0(obj->f40);
        g = (s32 *)cmd;
        cmd = (u8 *)cmd + 8;
        g[0] = (physAddr & 0xFFFFFF) | 0x05000000;
        g[1] = (obj->f50 << 30) | (fracBits << 14) | ((cmdBits & 0xFFF) << 2);
        obj->f50 = 0;
    }
    return cmd;
}

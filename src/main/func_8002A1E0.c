#include "common.h"

u8 *func_8002A1E0(u8 *obj, u8 *p) {
    *(u8 *)(obj + 0xD8) = *p++;
    *(u8 *)(obj + 0xCE) = *p++;
    *(u8 *)(obj + 0xCF) = *p++;
    return p;
}

void func_8002A174(u8 *obj, u8 *p) {
    u8 i = obj[0xDB];
    *(u8 *)(obj + i + 0x120) = *p++;
    *(u8 **)(obj + i * 4 + 0xE0) = p;
    *(s32 *)(obj + i * 4 + 0xF0) = *(s32 *)(obj + 0x38);
    *(s32 *)(obj + i * 4 + 0x100) = *(s32 *)(obj + 0x34);
    *(u8 *)(obj + i + 0x124) = obj[0xBC];
    *(f32 *)(obj + i * 4 + 0x128) = *(f32 *)(obj + 0x70);
    *(u16 *)(obj + i * 2 + 0x110) = *(u16 *)(obj + 0xA2);
    *(u16 *)(obj + i * 2 + 0x118) = *(u16 *)(obj + 0xA4);
    obj[0xDB] = obj[0xDB] + 1;
}

extern f64 D_80055F38;

u8 *func_8002A0E4(u8 *obj, u8 *p) {
    s32 v = *p++;
    f32 f;
    if (v & 0x80) {
        v |= ~0xFF;
    }
    f = (f32)((f64)(f32)v / D_80055F38);
    *(f32 *)(obj + 0x30) = (*(f32 *)(obj + 0x30) - *(f32 *)(obj + 0x90)) + f;
    *(f32 *)(obj + 0x90) = f;
    return p;
}

s8 func_800293DC(u8);

u8 *func_8002A3E4(u8 *obj, u8 *p) {
    s8 v = func_800293DC(*p++);
    *(s8 *)(obj + 0xBD) = v;
    *(s8 *)(obj + 0xBD) = v + *p++;
    return p;
}

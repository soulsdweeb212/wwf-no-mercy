#include "common.h"

u8 *func_8002A174(u8 *obj, u8 *p) {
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
    return p;
}

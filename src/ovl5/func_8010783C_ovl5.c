#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014E100, an Ovl5Scene */
typedef struct {
    s32 kind;
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013A690_ovl5(s32, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
void func_8013BB54_ovl5(s32, s32, s32, s32, s32, s32, u32 *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013CA58_ovl5 */
void func_8013CA58_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32);
#endif
void func_8013D534_ovl5(s32, s32, s32, s32, s16, s16, s32);
void func_8013EC90_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014E100 */
extern Scene D_8014E100;
#endif

void func_8010783C_ovl5(u8 arg0) {
    u32 lit[4] = { 0xFF3FFF3F, 0xFF3FFF3F, 0xFF3FFF3F, 0xFF3FFF3F };
    u32 dark[4] = { 0x204000FF, 0x204000FF, 0x204000FF, 0x204000FF };
    Arg pos;
    f32 sx;
    f32 sy;
    s32 i;
    s32 x;
    s32 y;

    func_8013A690_ovl5(0, 0, 0x4999, 0x4998);
    func_8013BB54_ovl5(0, 4, 0, 0x2C, 1, 1, dark, -1, -1);
    sx = 0.0f;
    sy = 0.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(0, 4, 6, (intptr_t)&sx, (intptr_t)&sy, 0);
#else
    func_801409D4_ovl5(0, 4, 6, &sx, &sy, 0);
#endif
    func_8013D534_ovl5(0, 5, 0, 0x2C, 0x4A0E, 0x4A0D, 0);
    func_8013D534_ovl5(0, 6, 0, 0x2C, 0x4A0E, 0x4A0D, 0);
    func_8013D534_ovl5(0, 7, 0, 0x2C, 0x4A0E, 0x4A0D, 1);
    sx = 0.0f;
    sy = 1.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 5, 6, (intptr_t)&sx, (intptr_t)&sy, 0);
    func_801409D4_ovl5(0, 6, 6, (intptr_t)&sx, (intptr_t)&sy, 0);
    func_801409D4_ovl5(0, 7, 6, (intptr_t)&sy, (intptr_t)&sx, 0);
#else
    func_801409D4_ovl5(0, 5, 6, &sx, &sy, 0);
    func_801409D4_ovl5(0, 6, 6, &sx, &sy, 0);
    func_801409D4_ovl5(0, 7, 6, &sy, &sx, 0);
#endif
    func_8013CA58_ovl5(0, 8, 9, 0xDC, 0x28, 0xF0, 0x14, 4, 0x204000FF, 0x4A0E, 0x4A0D);
    for (i = 0xB; i < 0x11; i++) {
        func_8013BB54_ovl5(0, i, 0, 0, 0xA, 1, lit, -1, -1);
    }
    for (i = 0x11; i < 0x17; i++) {
        func_8013BB54_ovl5(0, i, 0, 0, 1, 0xA, lit, -1, -1);
    }
    func_8013EC90_ovl5(0, 0x3F, 0xA0, 0x78, 0xC8, 0x64, -1, -1, 0);
    func_8013AB54_ovl5(0, 0x46, 0x78, 0x98, 0xE, 0xC, "Yes", 5, -1, -1);
    func_8013AB54_ovl5(0, 0x47, 0xC8, 0x98, 0xE, 0xC, "No", 5, -1, -1);
    func_801390A8_ovl5(0, 0x48, 0x78, 0x98, 0x40, 0x10, 0x4A24, 0x4A23, 0x46, -1, 0);
    func_801390A8_ovl5(0, 0x49, 0xC8, 0x98, 0x40, 0x10, 0x4A28, 0x4A27, 0x47, -1, 0);
    func_801409D4_ovl5(0, 0x3F, 0xA, -0x1388, 0, 0);
    func_801409D4_ovl5(0, 0x46, 0xA, -0x1B58, 0, 0);
    func_801409D4_ovl5(0, 0x47, 0xA, -0x1B58, 0, 0);
    func_801409D4_ovl5(0, 0x48, 0xA, -0x1770, 0, 0);
    func_801409D4_ovl5(0, 0x49, 0xA, -0x1770, 0, 0);
    func_801390A8_ovl5(0, 0x29, 0, 0, 0x10, 0x10, 0x49E4, 0x49E3, -1, -1, 0);
    func_801390A8_ovl5(0, 0x2A, 0, 0, 0x10, 0x10, 0x49E6, 0x49E5, -1, -1, 0);
    func_801390A8_ovl5(0, 0x2B, 0, 0, 0x10, 0x10, 0x49F0, 0x49EF, -1, -1, 0);
    func_801390A8_ovl5(0, 0x2C, 0, 0, 0x10, 0x10, 0x49F4, 0x49F3, -1, -1, 0);
    func_801390A8_ovl5(0, 0x2D, 0, 0, 0x10, 0x10, 0x49EC, 0x49EB, -1, -1, 0);
    func_801390A8_ovl5(0, 0x2E, 0, 0, 0x10, 0x10, 0x49EE, 0x49ED, -1, -1, 0);
    func_801390A8_ovl5(0, 0x2F, 0, 0, 0x10, 0x10, 0x49E8, 0x49E7, -1, -1, 0);
    func_801390A8_ovl5(0, 0x32, 0, 0, 0x10, 0x10, 0x49E8, 0x49E7, -1, -1, 0);
    func_801390A8_ovl5(0, 0x30, 0, 0, 0x10, 0x10, 0x49E8, 0x49E7, -1, -1, 0);
    func_801390A8_ovl5(0, 0x31, 0, 0, 0x10, 0x10, 0x49E8, 0x49E7, -1, -1, 0);
    func_801409D4_ovl5(0, 0x32, 5, 0x5A, 0, 0);
    func_801409D4_ovl5(0, 0x30, 5, 0xB4, 0, 0);
    func_801409D4_ovl5(0, 0x31, 5, 0x10E, 0, 0);
    func_8013AB54_ovl5(0, 0x33, 0, 0, 8, 0x10, "Decision", 5, -1, -1);
    func_8013AB54_ovl5(0, 0x34, 0, 0, 8, 0x10, "Preview", 5, -1, -1);
    func_8013AB54_ovl5(0, 0x4C, 0, 0, 8, 0x10, "Default", 5, -1, -1);
    func_801390A8_ovl5(0, 0x37, 0x46, 0x1C, 0x60, 0x20, 0x4A30, 0x4A2F, -1, -1, 0);
    func_8013AB54_ovl5(0, 0x4A, 0x10E, 0x24, 8, 0x10, "Not able to edit", 5, -1, -1);
    func_801409D4_ovl5(0, 0x4A, 0x25, 1, 0, 0);
    x = 0xAB;
    y = 0x1E;
#ifdef TARGET_PC
    /* PC: Ovl5Scene names the scene's state at +0 unk0. */
    switch (D_8014E100.unk0) {
#else
    switch (D_8014E100.kind) {
#endif
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_801390A8_ovl5(0, 0x38, x, y, 0x60, 0x10, 0x4A38, 0x4A37, -1, -1, 0);
        break;
    case 6:
        func_801390A8_ovl5(0, 0x38, x - 0x10, y, 0x40, 0x10, 0x4A2C, 0x4A2B, -1, -1, 0);
        break;
    case 7:
    case 8:
        func_801390A8_ovl5(0, 0x38, x - 0x10, y, 0x40, 0x10, 0x4A06, 0x4A05, -1, -1, 0);
        break;
    default:
        func_801390A8_ovl5(0, 0x38, x, y, 0x60, 0x10, 0x4A38, 0x4A37, -1, -1, 0);
        break;
    }
    if (arg0 != 0) {
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
        func_801409D4_ovl5(0, 4, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        pos.x = 0.0f;
        pos.y = 44.0f;
        func_801409D4_ovl5(0, 4, 2, (s32)pos.x, (s32)pos.y, 0);
        pos.y = 42.0f;
        func_801409D4_ovl5(0, 5, 2, (s32)pos.x, (s32)pos.y, 0);
        pos.y = 242.0f;
        func_801409D4_ovl5(0, 6, 2, (s32)pos.x, (s32)pos.y, 0);
        pos.x = 140.0f;
        pos.y = 42.0f;
        func_801409D4_ovl5(0, 7, 2, (s32)pos.x, (s32)pos.y, 0);
        pos.x = 140.0f;
        pos.y = 200.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 4, 6, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
        func_801409D4_ovl5(0, 4, 6, &pos.x, &pos.y, 0);
#endif
        pos.x = 140.0f;
        pos.y = 1.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 5, 6, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
        func_801409D4_ovl5(0, 6, 6, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
        func_801409D4_ovl5(0, 5, 6, &pos.x, &pos.y, 0);
        func_801409D4_ovl5(0, 6, 6, &pos.x, &pos.y, 0);
#endif
        pos.x = 1.0f;
        pos.y = 200.0f;
#ifdef TARGET_PC
        /* PC: as above. */
        func_801409D4_ovl5(0, 7, 6, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
        func_801409D4_ovl5(0, 7, 6, &pos.x, &pos.y, 0);
#endif
        func_801409D4_ovl5(0, 0x37, 0x10, 0xA, 0, 0);
        func_801409D4_ovl5(0, 0x37, 0, 0, -0xC8, 0);
    } else {
        func_801409D4_ovl5(0, 0, 0, 0, 0x64, 0);
        func_801409D4_ovl5(0, 5, 0xA, -0x64, 0, 0);
        func_801409D4_ovl5(0, 6, 0xA, -0x64, 0, 0);
        func_801409D4_ovl5(0, 7, 0xA, -0x64, 0, 0);
        func_801409D4_ovl5(0, 8, 0xA, -0x64, 0, 1);
    }
}

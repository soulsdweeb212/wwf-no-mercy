#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page List;
#else
typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;
#endif

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[4];
    s16 unk268;
    u8 pad26A[0xAE];
} Man; /* 0x318 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;        /* N64 +0x000 */
    u8 pad4[0x14];   /* N64 +0x004 */
    List *unk18;     /* N64 +0x018 */
    u8 pad1C[0x6D8]; /* N64 +0x01C */
    Man *unk4BC;     /* N64 +0x4BC */
    s32 *unk4C0;     /* N64 +0x4C0 */
    s32 unk4C4;      /* N64 +0x4C4 */
    s32 unk4C8;      /* N64 +0x4C8 */
    u8 pad4CC[0x8];  /* N64 +0x4CC */
    s32 unk4D4;      /* N64 +0x4D4 */
    s8 unk4D8;       /* N64 +0x4D8 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4C8) == OVL5_SCENE_PC_OFFSET(0x4C8) &&
                   offsetof(Scene, unk4D4) == OVL5_SCENE_PC_OFFSET(0x4D4) &&
                   offsetof(Scene, unk4D8) == OVL5_SCENE_PC_OFFSET(0x4D8),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    u8 pad4[0x14];
    List *unk18;
    u8 pad1C[0x4A0];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
    s32 unk4C8;
    u8 pad4CC[8];
    s32 unk4D4;
    s8 unk4D8;
} Scene;
#endif

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0xF];
    u8 unk30[4];
} Pak;

s32 func_80036AD0(u8 *, char *, ...);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A830 and func_8000A888, which return u8 * texts; the texts stay u8 * here, and
 * func_8003D7C0 takes them as other overlay 5 files declare it. */
s32 func_8003D7C0(u8 *text);
#else
s32 func_8003D7C0(char *);
char *func_8000A830(s32, s32);
char *func_8000A888(s32, s32);
#endif
void func_800E3DD0_ovl1(void);
void func_800E430C_ovl1(u8 *);
Pak *func_800E5AF8_ovl1(void);
u8 *func_80130DF0_ovl5(s32, u8 *);
char *func_80136244_ovl5(s32);
u8 func_801362BC_ovl5(s32);
void func_8013655C_ovl5(s32 *, s32);
u8 func_80138EF8_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010783C_ovl5 (group A's section) */
void func_8010783C_ovl5(s32);
#endif
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013A690_ovl5(s32, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013BB54_ovl5(s32, s32, s32, s32, s32, s32, u32 *, s32, s32);
void func_8013F53C_ovl5(s32, s32, s32, s32, s32, s32, s32, u32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern u8 D_801507D1;
extern u8 D_801507D2;
extern s8 D_801507D3;
extern s32 D_801507D4;
extern u8 D_801507DC;
extern s32 D_801507E0;
extern Pak *D_801507E4;
extern s32 D_801507E8;
extern s8 D_801507F0;
extern s8 D_801507F2;
extern s32 D_8016DA2C;

/* Builds the screen: kind 7 the superstar data of the Game Pak and the Controller Pak, else the exchange with the Game Boy game. */
void func_80131848_ovl5(Scene *arg0) {
    u8 data[0x36];
    s32 ids[18];
    u8 buf[0x20];
    u32 colors[4] = { 0xBF000000, 0xBF000000, 0xBF000000, 0xBF000000 };
#ifdef TARGET_PC
    /* PC: u8 * texts, as above. */
    u8 *name;
    u8 *text;
#else
    char *name;
    char *text;
#endif
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    s32 id;

    if (func_80138EF8_ovl5()) {
        func_8010783C_ovl5(0);
        func_8013A690_ovl5(0, 0, 0x4995, 0x4994);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 100, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -100, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 4, 0, 0, -100, 0);
        func_801409D4_ovl5(0, 5, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 6, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 7, 0, 0x8000, -100, 0);
        if (arg0->unk0 == 7) {
            func_8013AB54_ovl5(1, 0, 0x64, 0x32, 0x10, 0x10, "Superstar Data", 5, -1, -1);
            func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 0);
            if (D_801507DC != 0) {
                func_8013B0D8_ovl5(1, 1, 0x5A, 0x69, 0xC, 0xE, "Game Pak", 5, 0, 0, 0x80, 0x10, 0x4A16, 0x4A15, -1, -1);
            } else {
                func_8013B0D8_ovl5(1, 1, 0x5A, 0x46, 0xC, 0xE, "Game Pak", 5, 0, 0, 0x80, 0x10, 0x4A16, 0x4A15, -1, -1);
            }
            func_801409D4_ovl5(1, 1, 0x10, 0xA, 0, 0);
            for (i = 0; i < 18; i++) {
                id = i + 0xA01;
                name = func_8000A888(id, 0);
                text = func_8000A830(id, 0);
                x = i / 9 * 0x40 + 0x3A;
                if (D_801507DC != 0) {
                    y = i % 9 * 12 + 0x77;
                } else {
                    y = i % 9 * 12 + 0x54;
                }
                if (func_8003D7C0(text) != 0) {
                    func_8013B0D8_ovl5(1, i + 3, x, y, 0xA, 0xA, name, 0x45, 0, 0, 0x40, 0xC, 0x4A1A, 0x4A19, -1, -1);
                } else {
                    func_8013B0D8_ovl5(1, i + 3, x, y, 0xA, 0xA, "No Data", 5, 0, 0, 0x40, 0xC, 0x4A1C, 0x4A1B, -1, -1);
                }
                func_801409D4_ovl5(1, i + 3, 8, 0xFF7F7F7F, 0, 0);
                func_801409D4_ovl5(1, i + 3, 0x10, 0xA, 0, 0);
            }
            if (D_801507DC != 0) {
                func_8013B0D8_ovl5(1, 2, 0xE6, 0x69, 0xC, 0xE, "Controller Pak", 5, 0, 0, 0x80, 0x10, 0x4A18, 0x4A17, -1, -1);
            } else {
                func_8013B0D8_ovl5(1, 2, 0xE6, 0x46, 0xC, 0xE, "Controller Pak", 5, 0, 0, 0x80, 0x10, 0x4A18, 0x4A17, -1, -1);
            }
            func_801409D4_ovl5(1, 2, 0x10, 0xA, 0, 0);
            for (i = 0; i < 18; i++) {
                id = i + 0xB01;
                name = func_8000A888(id, 0);
                text = func_8000A830(id, 0);
                x = i / 9 * 0x40 + 0xC6;
                if (D_801507DC != 0) {
                    y = i % 9 * 12 + 0x77;
                } else {
                    y = i % 9 * 12 + 0x54;
                }
                if (func_8003D7C0(text) != 0) {
                    func_8013B0D8_ovl5(1, i + 0x15, x, y, 0xA, 0xA, name, 0x45, 0, 0, 0x40, 0xC, 0x4A1A, 0x4A19, -1, -1);
                } else {
                    func_8013B0D8_ovl5(1, i + 0x15, x, y, 0xA, 0xA, "No Data", 5, 0, 0, 0x40, 0xC, 0x4A1C, 0x4A1B, -1, -1);
                }
                func_801409D4_ovl5(1, i + 0x15, 8, 0xFF7F7F7F, 0, 0);
                func_801409D4_ovl5(1, i + 0x15, 0x10, 0xA, 0, 0);
            }
            x = 0x34;
            y = 0xCD;
            func_8013B0D8_ovl5(1, 0x27, x, y, 0xC, 0xE, "Check", 5, 0, 0, 0x30, 0x10, 0x4A26, 0x4A25, -1, -1);
            func_8013B0D8_ovl5(1, 0x28, x + 0x36, y, 0xC, 0xE, "Clone", 5, 0, 0, 0x30, 0x10, 0x4A26, 0x4A25, -1, 0x27);
            func_8013B0D8_ovl5(1, 0x29, x + 0x6C, y, 0xC, 0xE, "Move", 5, 0, 0, 0x30, 0x10, 0x4A26, 0x4A25, -1, 0x27);
            func_8013B0D8_ovl5(1, 0x2A, x + 0xA2, y, 0xC, 0xE, "Erase", 5, 0, 0, 0x30, 0x10, 0x4A28, 0x4A27, -1, 0x27);
            func_8013B0D8_ovl5(1, 0x2B, x + 0xD8, y, 0xC, 0xE, "Decision", 5, 0, 0, 0x30, 0x10, 0x4A24, 0x4A23, -1, 0x27);
            if (D_801507DC != 0) {
                func_801409D4_ovl5(1, 0x27, 2, 0xC8, 0x34, 0);
                func_801409D4_ovl5(1, 0x27, 0x10, 0xA, 0, 0);
            } else {
                func_801409D4_ovl5(1, 0x27, 0x10, 0xA, 0, 3);
            }
            D_801507D3 = 0;
            func_801409D4_ovl5(1, 0x27, 8, 0xFF7F7F7F, 0, 3);
            func_801409D4_ovl5(1, D_801507D3 + 0x27, 8, -1, 0, 0);
            func_801390A8_ovl5(1, 0x2C, 0x113, 0x20, 0x40, 0x10, 0x49A9, 0x49A8, -1, -1, 0);
            func_801390A8_ovl5(1, 0x2D, 0x113, 0x2D, 0x40, 0x10, 0x49AB, 0x49AA, -1, 0x2C, 0);
            func_801390A8_ovl5(1, 0x2E, 0x113, 0x3A, 0x40, 0x10, 0x49AD, 0x49AC, -1, 0x2C, 0);
            func_801409D4_ovl5(1, 0x2C, 8, 0xFF7F7F7F, 0, 3);
            func_801409D4_ovl5(1, 0x2C, 0x10, 0xA, 0, 3);
            if (D_801507DC != 0) {
#ifdef TARGET_PC
                /* PC: a u8 * text, as above. */
                u8 *chosen;
#else
                char *chosen;
#endif

                arg0->unk18->unk0 = D_801507D4 < 0xB01 ? D_801507D4 - 0xA01 : D_801507D4 - 0xAEF;
                func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, -1, 0, 0);
                chosen = func_8000A888(D_801507D4, 0);
                func_80136244_ovl5(D_801507D4);
                func_8013F53C_ovl5(1, 0x2F, 0xA0, 0x4E, 0xE6, 0xE, 1, 0xFFFFFF, -1, -1);
                func_801409D4_ovl5(1, 0x2F, 0x10, 0xA, 0, 0);
                func_8013AB54_ovl5(1, 0x31, 0x32, 0x48, 0xC, 0xC, chosen, 9, -1, -1);
                func_801409D4_ovl5(1, 0x31, 0x10, 0xA, 0, 0);
                func_801362BC_ovl5(D_801507D4);
                D_801507D1 = 1;
            } else {
                D_801507D1 = 0;
            }
            func_800E3DD0_ovl1();
            n = 0;
            func_800E430C_ovl1(data);
            D_801507D2 = data[0x2D];
            for (i = 0; i < 18; i++) {
                id = i + 0xA01;
                text = func_8000A830(id, 0);
                if (text != NULL && func_8003D7C0(text) == 0) {
                    ids[n] = id;
                    n++;
                }
            }
            func_8013655C_ovl5(ids, n);
            D_8016DA2C = 0xA;
            D_801507DC = 0;
        } else {
            D_801507E4 = func_800E5AF8_ovl1();
            D_801507E8 = 0;
            for (i = 0; i < 4; i++) {
                D_801507E8 |= D_801507E4->unk30[i] << (i * 8);
            }
            D_801507F0 = D_801507E4->unk20;
            func_8013AB54_ovl5(1, 0, 0x50, 0x32, 0x10, 0x10, "Gameboy", 5, -1, -1);
            func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 0);
            func_8013BB54_ovl5(1, 1, 0x4A, 0x6E, 0x60, 0x60, colors, -1, -1);
            func_801409D4_ovl5(1, 1, 0, 0, -1000, 0);
            func_8013AB54_ovl5(1, 4, 0x4A, 0x46, 0xD, 0x10, "No Mercy GBC", 5, -1, -1);
            func_801409D4_ovl5(1, 4, 0x10, 0xA, 0, 0);
            func_801390A8_ovl5(1, 5, 0x4A, 0x76, 0x50, 0x50, 0x49A7, 0x49A6, 1, -1, 0);
            func_801390A8_ovl5(1, 6, 0x4A, 0x76, 0x50, 0x50, 0x49AF, 0x49AE, 1, -1, 0);
            func_801409D4_ovl5(1, 5, 0, 5, 0, 0);
            func_801409D4_ovl5(1, 6, 0, 5, 0, 0);
            func_801409D4_ovl5(1, 5, 0x27, 0, 0, 0);
            func_801409D4_ovl5(1, 6, 0x27, 1, 0, 0);
            func_8013F53C_ovl5(1, 2, 0x4A, 0x6E, 0x60, 0x60, 1, 0xFFFFFF, -1, -1);
            func_8013F53C_ovl5(1, 3, 0x4A, 0xBE, 0x60, 0x30, 1, 0xFFFFFF, 2, -1);
            func_801409D4_ovl5(1, 2, 0x10, 0xA, 0, 1);
            func_801409D4_ovl5(1, 2, 0xA, -100, 0, 1);
            func_8013B0D8_ovl5(1, 7, 0x5E, 0xB2, 0xC, 0xA, func_80130DF0_ovl5(D_801507E8, buf), 5, -20, 0, 0x60, 0xE, 0x4A10, 0x4A0F, -1, -1);
            func_801409D4_ovl5(1, 7, 0xA, -200, 0, 0);
            func_801390A8_ovl5(1, 8, 0x2C, 0xB2, 0x18, 0x10, 0x4AA8, 0x4AA7, -1, -1, 0);
            func_801409D4_ovl5(1, 8, 0xA, -300, 0, 0);
            func_801409D4_ovl5(1, 7, 0x10, 0xA, 0, 0);
            func_801409D4_ovl5(1, 8, 0x10, 0xA, 0, 0);
            func_801390A8_ovl5(1, 9, 0x40, 0xC5, 0x18, 0x18, 0x49D0, 0x49CF, -1, -1, 0);
            func_80036AD0(buf, "x %d", D_801507F0);
            func_8013AB54_ovl5(1, 0xA, 0x5A, 0xC5, 0xC, 0x10, buf, 5, -1, 9);
            func_801409D4_ovl5(1, 9, 0x10, 0xA, 0, 3);
            func_801390A8_ovl5(1, 0x1C, 0x22, 0xB2, 0x10, 0x10, 0x49EC, 0x49EB, -1, -1, 0);
            func_801390A8_ovl5(1, 0x1D, 0x72, 0xB2, 0x10, 0x10, 0x49EE, 0x49ED, -1, -1, 0);
            func_8013BB54_ovl5(1, 0xD, 0xF6, 0x6E, 0x60, 0x60, colors, -1, -1);
            func_801409D4_ovl5(1, 0xD, 0, 0, -1000, 0);
            func_8013AB54_ovl5(1, 0x10, 0xF6, 0x46, 0x10, 0x10, "No Mercy", 5, -1, -1);
            func_801409D4_ovl5(1, 0x10, 0x10, 0xA, 0, 0);
            func_801390A8_ovl5(1, 0x11, 0xEE, 0x76, 0x50, 0x50, 0x49A3, 0x49A2, -1, -1, 0);
            func_801390A8_ovl5(1, 0x12, 0xFE, 0x76, 0x50, 0x50, 0x49A5, 0x49A4, -1, -1, 0);
            func_801409D4_ovl5(1, 0x11, 0, 5, 0, 0);
            func_801409D4_ovl5(1, 0x12, 0, 5, 0, 0);
            func_801409D4_ovl5(1, 0x11, 0x27, 0, 0, 0);
            func_801409D4_ovl5(1, 0x12, 0x27, 1, 0, 0);
            func_8013F53C_ovl5(1, 0xE, 0xF6, 0x6E, 0x60, 0x60, 1, 0xFFFFFF, -1, -1);
            func_8013F53C_ovl5(1, 0xF, 0xF6, 0xBE, 0x60, 0x30, 1, 0xFFFFFF, 0xE, -1);
            func_801409D4_ovl5(1, 0xE, 0x10, 0xA, 0, 1);
            func_801409D4_ovl5(1, 0xE, 0xA, -100, 0, 1);
            func_8013B0D8_ovl5(1, 0x13, 0x10A, 0xB2, 0xC, 0xA, func_80130DF0_ovl5(arg0->unk4D4, buf), 5, -20, 0, 0x60, 0xE, 0x4A10, 0x4A0F, -1, -1);
            func_801409D4_ovl5(1, 0x13, 0xA, -200, 0, 0);
            func_801390A8_ovl5(1, 0x14, 0xD8, 0xB2, 0x18, 0x10, 0x4AA8, 0x4AA7, -1, -1, 0);
            func_801409D4_ovl5(1, 0x14, 0xA, -300, 0, 0);
            func_801409D4_ovl5(1, 0x13, 0x10, 0xA, 0, 3);
            func_801409D4_ovl5(1, 0x14, 0x10, 0xA, 0, 3);
            func_801390A8_ovl5(1, 0x15, 0xEC, 0xC5, 0x18, 0x18, 0x49D0, 0x49CF, -1, -1, 0);
            func_80036AD0(buf, "x %d", arg0->unk4D8);
            func_8013AB54_ovl5(1, 0x16, 0x106, 0xC5, 0xC, 0x10, buf, 5, -1, 0x15);
            func_801409D4_ovl5(1, 0x15, 0x10, 0xA, 0, 3);
            func_8013B0D8_ovl5(1, 0x19, 0xA0, 0x5A, 0xC, 0xE, "Quit", 5, 0, 0, 0x40, 0x10, 0x4A28, 0x4A27, -1, -1);
            func_8013B0D8_ovl5(1, 0x1A, 0xA0, 0x72, 9, 0xE, "Money&Medals", 5, 0, 0, 0x40, 0x10, 0x4A26, 0x4A25, -1, 0x19);
            func_8013B0D8_ovl5(1, 0x1B, 0xA0, 0x8A, 0xB, 0xE, "Superstar", 5, 0, 0, 0x40, 0x10, 0x4A26, 0x4A25, -1, 0x19);
            func_801409D4_ovl5(1, 0x19, 0x10, 0xA, 0, 3);
            func_801390A8_ovl5(1, 0x1E, 0xA0, 0xBE, 0x20, 0x20, 0x49B1, 0x49B0, -1, -1, 0);
            func_801409D4_ovl5(1, 0x1E, 0x28, 0, 0, 0);
            func_801409D4_ovl5(1, 0x1E, 0x10, 0xA, 0, 0);
            arg0->unk18->unk0 = 0;
            func_801409D4_ovl5(1, 0x19, 8, 0xFF7F7F7F, 0, 3);
            func_801409D4_ovl5(1, arg0->unk18->unk0 + 0x19, 8, -1, 0, 0);
            arg0->unk4BC[0].unk254 = -200.0f;
            arg0->unk4BC[0].unk258 = 120.0f;
            arg0->unk4BC[0].unk25C = -350.0f;
            arg0->unk4BC[0].unk260 = 0x71C;
            arg0->unk4C4 = 0x80;
            arg0->unk4C0[0] = -15;
            arg0->unk4BC[1].unk254 = 200.0f;
            arg0->unk4BC[1].unk258 = 120.0f;
            arg0->unk4BC[1].unk25C = -350.0f;
            arg0->unk4BC[1].unk260 = 0x8E3;
            arg0->unk4C8 = 0x80;
            arg0->unk4C0[1] = -15;
            D_801507F2 = 0;
            D_8016DA2C = 0xA;
            arg0->unk4BC[1].unk268 = 0xC00;
        }
        D_801507E0 = 0;
    }
}

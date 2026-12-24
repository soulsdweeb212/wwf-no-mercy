#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 and overlay 4 use the addresses of D_801503D8 and D_801503F8 for variables of their own; overlay 5's
 * have the mark _ovl5. */
#define D_801503D8 D_801503D8_ovl5
#define D_801503F8 D_801503F8_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Node;
#else
typedef struct Node {
    s32 cursor;
    struct Node *back;
    char pad8[0xC];
} Node;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;           /* N64 +0x000 */
    char unk4[0xA];     /* N64 +0x004 */
    u16 unkE;           /* N64 +0x00E */
    char pad10[0x6];    /* N64 +0x010 */
    u16 unk16;          /* N64 +0x016 */
    Node *unk18;        /* N64 +0x018 */
    Node *unk1C;        /* N64 +0x01C */
    Node unk20[0x1C];   /* N64 +0x020 */
    char pad250[0x278]; /* N64 +0x250 */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4[1];      /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char unk4[0xA];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    Node *unk18;
    Node *unk1C;
    Node unk20[0x1C];
    char pad250[0x270];
    s32 *unk4C0;
    s32 unk4C4[1];
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

void bzero(void *, s32);
s32 func_80036AD0(u8 *, char *, ...);
void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
s32 func_80113BA4_ovl5(u8 *);
void func_80113BDC_ovl5(u8 *, u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern s32 D_801477C8;
extern char D_8014C4EC[];      /* "%c" */
extern s32 D_80150318;
extern u8 *D_80150330;
extern s32 D_80150334;
extern s32 D_80150338;
extern u8 D_801503D8[];
extern s32 D_801503F8;
extern u8 D_801503FC;

/* Keyboard screen: cursor (0 to 0x59 keys, 0x5A Decision, 0x5B Cancel) and editing of the text. */
void func_80112ADC_ovl5(Scene *arg0) {
    Arg pos;
    u8 buf[0x20];
    char keys[] = "abcdefghijklmnopqrstuvwxyz    ABCDEFGHIJKLMNOPQRSTUVWXYZ    0123456789     .,'\"&?!/-:()   ";
    s32 old;
    s32 oldPos;
    s32 len;
    s32 i;
    s32 x;
    s32 y;
    s32 col;
    s32 flag;

    *arg0->unk4C4 = 0x80;   /* not unk4C4[0]: the ROM's order of these three lines */
    oldPos = D_801503F8;
    old = arg0->unk18->cursor;
    len = func_80113BA4_ovl5(D_801503D8);
    if (len < D_80150338) {
        func_801409D4_ovl5(1, 1, 8, 0xFF7F7F7F, 0, 0);
        if (arg0->unk18->cursor == 0x5A) {
            arg0->unk18->cursor = 0x5B;
        }
    } else if (arg0->unk18->cursor != 0x5A) {
        func_801409D4_ovl5(1, 1, 8, -1, 0, 0);
    }
    if (D_801503FC != 0) {
        func_800030F4();
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 0xA, 0x20, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
        func_801409D4_ovl5(0, 0xA, 0x20, &pos.x, &pos.y, 0);
#endif
        func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 100, 30, 0x4A02, 0x4A01, -1, -1, 1);
        func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
        func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
        func_801409D4_ovl5(0, 0xA, 0, 5, 100, 0);
    }
    D_801503FC = 0;
    if (arg0->unk16 & 0x200) {
        if (arg0->unk18->cursor == 0x5A) {
            arg0->unk18->cursor = 0x5B;
        } else if (arg0->unk18->cursor == 0x5B) {
            if (len >= D_80150338) {
                arg0->unk18->cursor = 0x5A;
            }
        } else {
            arg0->unk18->cursor--;
            if ((arg0->unk18->cursor + 15) % 15 == 14) {
                arg0->unk18->cursor += 15;
            }
        }
    }
    if (arg0->unk16 & 0x100) {
        if (arg0->unk18->cursor == 0x5A) {
            arg0->unk18->cursor = 0x5B;
        } else if (arg0->unk18->cursor == 0x5B) {
            if (len >= D_80150338) {
                arg0->unk18->cursor = 0x5A;
            }
        } else {
            arg0->unk18->cursor++;
            if (arg0->unk18->cursor % 15 == 0) {
                arg0->unk18->cursor -= 15;
            }
        }
    }
    if (arg0->unk16 & 0x400) {
        if (arg0->unk18->cursor == 0x5A) {
            arg0->unk18->cursor = 0;
        } else if (arg0->unk18->cursor == 0x5B) {
            arg0->unk18->cursor = 5;
        } else {
            arg0->unk18->cursor += 15;
            if (arg0->unk18->cursor >= D_80150318) {
                if (arg0->unk18->cursor < D_80150318 + 5 && len >= D_80150338) {
                    arg0->unk18->cursor = 0x5A;
                } else if (arg0->unk18->cursor < D_80150318 + 10) {
                    arg0->unk18->cursor = 0x5B;
                } else {
                    arg0->unk18->cursor -= D_80150318;
                }
            }
        }
    }
    if (arg0->unk16 & 0x800) {
        if (arg0->unk18->cursor == 0x5A) {
            arg0->unk18->cursor = 0x4B;
        } else if (arg0->unk18->cursor == 0x5B) {
            arg0->unk18->cursor = 0x50;
        } else {
            arg0->unk18->cursor -= 15;
            if (arg0->unk18->cursor < 0) {
                if (arg0->unk18->cursor < -10 && len >= D_80150338) {
                    arg0->unk18->cursor = 0x5A;
                } else if (arg0->unk18->cursor < -5) {
                    arg0->unk18->cursor = 0x5B;
                } else {
                    arg0->unk18->cursor += D_80150318;
                }
            }
        }
    }
    if (arg0->unkE & 0x1000) {
        if (arg0->unk18->cursor == 0x5A) {
            func_80108548_ovl5(0x413, 0x80);
            func_80113BDC_ovl5(D_80150330, D_801503D8);
            if (D_801477C8 < 0) {
                arg0->unk18 = arg0->unk18->back;
                return;
            }
            arg0->unk18 = &arg0->unk20[D_801477C8];
            return;
        } else if (arg0->unk18->cursor == 0x5B) {
            arg0->unk18 = arg0->unk18->back;
            return;
        } else if (len >= D_80150338) {
            arg0->unk18->cursor = 0x5A;
        }
    }
    if (arg0->unkE & 0x4000) {
        if (func_80113BA4_ovl5(D_801503D8) == 0 && arg0->unk18->cursor != 0x5B) {
            func_80108548_ovl5(0x403, 0x80);
            if (D_801503F8 != 0) {
                D_801503F8--;
            } else {
                arg0->unk18->cursor = 0x5B;
            }
            bzero(arg0->unk4, 0x14);
        }
    }
    if (arg0->unk18->cursor != old) {
        func_80108548_ovl5(0x401, 0x80);
        if (old == 0x5A || old == 0x5B) {
            func_801409D4_ovl5(1, old - 0x57, 8, 0xFF7F7F7F, 0, 0);
            flag = 1;
        } else {
            flag = 0;
        }
        pos.n = 2;
        if (arg0->unk18->cursor == 0x5A) {
            pos.x = 76.0f;
            pos.y = 210.0f;
        } else if (arg0->unk18->cursor == 0x5B) {
            pos.x = 160.0f;
            pos.y = 210.0f;
        } else {
            col = arg0->unk18->cursor % 15;
            if (col < 5) {
                pos.x = (col - 8) * 14 + 160;
            } else if (col < 10) {
                pos.x = (col - 7) * 14 + 160;
            } else {
                pos.x = (col - 6) * 14 + 160;
            }
            pos.y = arg0->unk18->cursor / 15 * 16 + 100;
        }
        if (arg0->unk18->cursor == 0x5A || arg0->unk18->cursor == 0x5B) {
            func_801409D4_ovl5(1, arg0->unk18->cursor - 0x57, 8, -1, 0, 0);
        }
        func_801409D4_ovl5(0, 0xA, 2, (s32)pos.x, (s32)pos.y, 0);
        if (flag) {
            if (arg0->unk18->cursor >= 0 && arg0->unk18->cursor < 0x5A) {
                func_800030F4();
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(0, 0xA, 0x20, (intptr_t)&pos.x, (intptr_t)&pos.y, 0);
#else
                func_801409D4_ovl5(0, 0xA, 0x20, &pos.x, &pos.y, 0);
#endif
                func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 20, 20, 0x4A02, 0x4A01, -1, -1, 1);
                func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
                func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
                func_801409D4_ovl5(0, 0xA, 0, 5, 100, 0);
            }
        } else if (arg0->unk18->cursor == 0x5A || arg0->unk18->cursor == 0x5B) {
            D_801503FC = 1;
        }
    }
    if (arg0->unkE & 0x20) {
        if (D_801503F8 > 0) {
            func_80108548_ovl5(0x405, 0x80);
            D_801503F8--;
        }
    }
    if (arg0->unkE & 0x10) {
        len = func_80113BA4_ovl5(D_801503D8);
        if (D_801503F8 < D_80150334 - 1 && D_801503F8 < len) {
            func_80108548_ovl5(0x405, 0x80);
            D_801503F8++;
        }
    }
    if (arg0->unkE & 1) {
        func_80108548_ovl5(0x405, 0x80);
        x = 160 - (s32)((D_80150334 - 1) * 5.0f);
        y = 80;
        for (i = D_80150334 - 1; i > D_801503F8; i--) {
            D_801503D8[i] = D_801503D8[i - 1];
            func_80036AD0(buf, D_8014C4EC, D_801503D8[i]);
            func_8013AB54_ovl5(1, i + 0xD, i * 10 + x, y, 10, 12, buf, 0x2005, -1, -1);
            func_801409D4_ovl5(1, i + 0xD, 0, 0x8005, 0, 0);
        }
        D_801503D8[D_801503F8] = ' ';
        func_8013AB54_ovl5(1, D_801503F8 + 0xD, x + D_801503F8 * 10, y, 10, 12, " ", 0x2005, -1, -1);
        func_801409D4_ovl5(1, D_801503F8 + 0xD, 0, 0x8005, 0, 0);
        if (D_801503F8 < D_80150334 - 1) {
            D_801503F8++;
        }
    }
    len = func_80113BA4_ovl5(D_801503D8);
    if (arg0->unkE & 0x8000) {
        if (arg0->unk18->cursor >= 0 && arg0->unk18->cursor < 0x5A) {
            func_80108548_ovl5(0x405, 0x80);
            x = 160 - (s32)((D_80150334 - 1) * 5.0f);
            y = 80;
            D_801503D8[D_801503F8] = keys[arg0->unk18->cursor];
            func_80036AD0(buf, D_8014C4EC, D_801503D8[D_801503F8]);
            func_8013AB54_ovl5(1, D_801503F8 + 0xD, x + D_801503F8 * 10, y, 10, 12, buf, 0x2005, -1, -1);
            func_801409D4_ovl5(1, D_801503F8 + 0xD, 0, 0x8005, 0, 0);
            if (++D_801503F8 >= D_80150334) {
                D_801503F8 = D_80150334 - 1;
            }
        } else if (arg0->unk18->cursor == 0x5A && len >= D_80150338) {
            func_80108548_ovl5(0x413, 0x80);
            func_80113BDC_ovl5(D_80150330, D_801503D8);
            if (D_801477C8 < 0) {
                arg0->unk18 = arg0->unk18->back;
                return;
            }
            arg0->unk18 = &arg0->unk20[D_801477C8];
            return;
        } else if (arg0->unk18->cursor == 0x5B) {
            func_80108548_ovl5(0x403, 0x80);
            arg0->unk18 = arg0->unk18->back;
            return;
        }
    } else if (arg0->unkE & 0x4000) {
        if (arg0->unk18->cursor == 0x5B) {
            func_80108548_ovl5(0x403, 0x80);
            arg0->unk18 = arg0->unk18->back;
            return;
        }
        len = func_80113BA4_ovl5(D_801503D8);
        if (D_801503F8 < len) {
            func_80108548_ovl5(0x403, 0x80);
            for (i = D_801503F8; i < D_80150334; i++) {
                x = 160 - (s32)((D_80150334 - 1) * 5.0f);
                y = 80;
                D_801503D8[i] = D_801503D8[i + 1];
                func_80036AD0(buf, D_8014C4EC, D_801503D8[i]);
                func_8013AB54_ovl5(1, i + 0xD, x + i * 10, y, 10, 12, buf, 0x2005, -1, -1);
                func_801409D4_ovl5(1, i + 0xD, 0, 0x8005, 0, 0);
            }
        } else if (len != 0) {
            D_801503F8--;
            for (i = D_801503F8; i < D_80150334; i++) {
                func_80108548_ovl5(0x403, 0x80);
                x = 160 - (s32)((D_80150334 - 1) * 5.0f);
                y = 80;
                D_801503D8[i] = D_801503D8[i + 1];
                func_80036AD0(buf, D_8014C4EC, D_801503D8[i]);
                func_8013AB54_ovl5(1, i + 0xD, x + i * 10, y, 10, 12, buf, 0x2005, -1, -1);
                func_801409D4_ovl5(1, i + 0xD, 0, 0x8005, 0, 0);
            }
        }
    }
    if (arg0->unk18->cursor >= 0x5A) {
        func_801409D4_ovl5(1, 6, 0, 0x80, 100, 0);
    } else {
        func_801409D4_ovl5(1, 6, 0, 5, 100, 0);
    }
    if (D_801503F8 != oldPos) {
        x = 160 - (s32)((D_80150334 - 1) * 5.0f) + D_801503F8 * 10;
        y = 80;
        func_801409D4_ovl5(1, 6, 2, x, y, 0);
    }
    arg0->unk4C4[0] = 0x80;
    *arg0->unk4C0 = -0x12;
}

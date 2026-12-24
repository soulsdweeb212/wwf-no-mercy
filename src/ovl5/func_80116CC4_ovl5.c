#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses the addresses of D_801502F8, D_80150410 and D_80150418 for variables of their own; overlay 5's
 * have the mark _ovl5. */
#define D_801502F8 D_801502F8_ovl5
#define D_80150410 D_80150410_ovl5
#define D_80150418 D_80150418_ovl5
#endif

#ifdef TARGET_PC
/* PC: a place is port_decls.h's Ovl5Place, the record of D_801477D0's table. */
typedef Ovl5Place Place;
#else
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 angle;
} Place;
#endif

typedef struct { s8 b[3]; } Part;
typedef union { s8 b[63]; Part p[21]; } Parts;   /* 21 parts of {item, colour, second colour} */

typedef struct {
    char pad0[0x254];
    Place unk254;
    char pad264[0x4B];
    Parts parts;
    char pad2EE[0xE];
    s16 unk2FC;
} Man;

typedef struct {
    f32 x;
    f32 y;
    u16 held;
    u16 pressed;
    u16 released;
    u16 changed;
    u16 repeat;
    u16 repeat2;
} Input;

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page, and the fields of the scene (Ovl5Scene) that this file uses
 * lie where Ovl5Scene has them: its page rows and pointers are larger on the PC. */
typedef Ovl5Page Entry;
typedef struct {
    s32 unk0;           /* N64 +0x000 */
    Input unk4;         /* N64 +0x004 */
    Entry *unk18;       /* N64 +0x018 */
    char pad1C[0x4CE];  /* N64 +0x01C */
    Parts unk2B6;       /* N64 +0x2B6 */
    char pad2F5[0x1CB]; /* N64 +0x2F5 */
    Man *unk4BC;        /* N64 +0x4BC */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4[6];      /* N64 +0x4C4 */
    s32 unk4DC;         /* N64 +0x4DC */
    s16 unk4E0[1];      /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk2B6) == OVL5_SCENE_PC_OFFSET(0x2B6) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
} Entry;

typedef struct {
    s32 unk0;
    Input unk4;
    Entry *unk18;
    char pad1C[0x29A];
    Parts unk2B6;
    char pad2F5[0x1C7];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4[6];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s32 v[23]; } PartMap;

void bzero(void *, s32);
s32 func_80036AD0(char *, char *, ...);
void func_8001A4A4(s32, s32, Parts *, s32);
s32 func_8001A97C(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_80116830_ovl5(u8);
void func_8011AF2C_ovl5(s32, s32, s32, s32);
u8 *func_8011B998_ovl5(s32, s32, u8 *);
#ifdef TARGET_PC
/* PC: func_8011BB20_ovl5's definition returns a u8 (docs/port.md, "Prototypes on PC"). */
u8 func_8011BB20_ovl5(s32 arg0, s32 arg1, s32 arg2);
#else
s32 func_8011BB20_ovl5(s32, s32, s32);
#endif
u8 *func_8011BBD0_ovl5(s32, s32, s32, u8, u8 *, s32, s16 *);
void func_8011BE74_ovl5(s32, s32, u8 *);
void func_8011BF94_ovl5(s32, s32, s32, u8, Scene *);
u8 func_8011C638_ovl5(Scene *, s32, s32, s32, u8);
void func_8011C858_ovl5(s32, s32, s32, u8);
u8 func_8011CB7C_ovl5(Scene *, s32, s32, s32, s32, s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif
void func_80145754_ovl5(void);
s32 func_801458A0_ovl5(s32);
extern s32 D_8014748C[][5];
extern s32 D_801475E0[][5];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801477D0, whose kindTexts the N64 reaches as D_801478E4[kind] */
extern Place D_801477D0[];
extern char *D_801478E4[];
#endif
extern char D_8014BDC4[];      /* "%s" */
extern PartMap D_8014C7A8;     /* part number of each setting */
extern s32 D_801502F4;
extern s32 D_801502F8;
extern s32 D_801502FC;
extern s32 D_80150318;
extern s32 D_8015031C;
extern s32 D_80150410;
extern s32 D_80150414;
extern s32 D_80150418;
extern s32 D_8015041C;
extern s32 D_80150420;
extern s32 D_80150424;
extern s8 *D_80150428;
extern s32 D_8015042C[2];
extern s32 D_80150434[2];
extern u8 D_8015043C;
extern s32 D_80150440;
extern s32 D_80150444;
extern u8 D_80150448;
extern u8 D_80150449;
extern s32 D_80150458;
extern u8 D_8016D9D8;

/* Costume part page: state 0 the rows, 1 the open list of items, 2 the question about the gender. */
void func_80116CC4_ovl5(Scene *arg0) {
    Arg a;
    u8 item[0x20];
    char text[0x20];
    s32 col[2];
    s32 dir = 0;
    PartMap map = D_8014C7A8;
    s32 i;
    s32 kind;
    s32 blocked;
    s32 old;
    s32 count;
    s32 first;
    s32 second;

    if (D_80150458 >= -2) {
        D_80150458--;
    }
    if (D_80150458 <= 0) {
        *arg0->unk4C0 = 0;
    }
    blocked = 0;
    if (D_8015031C == 7) {
        if (func_8001A97C(arg0->unk4BC->parts.b[map.v[17] * 3]) == 0) {
            blocked = 1;
            func_801409D4_ovl5(1, 0x13, 8, 0xFF3F3F3F, 0, 1);
        } else {
            func_801409D4_ovl5(1, 0x13, 8, -1, 0, 1);
        }
    }
    kind = D_8014748C[D_80150420][arg0->unk18->unk0];
    if (kind == 0x1C || kind == 0x1D) {
        func_801409D4_ovl5(1, 0x22, 0, 0x8005, 0, 0);
        func_801409D4_ovl5(1, 0x23, 0, 0x8005, 0, 0);
        func_801409D4_ovl5(1, 0x24, 0, 0x8005, 0, 0);
    } else {
        func_801409D4_ovl5(1, 0x22, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x23, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x24, 0, 0x80, 0, 0);
    }
    if (D_80150424 == 0 && (kind == 0x17 || kind == 0x18 || kind == 0x19 || kind == 0x1A)) {
        if (func_801409D4_ovl5(1, 0x20, 0x16, 0, 0, 0) == 0 || D_801502F4 != kind) {
#ifdef TARGET_PC
            /* PC: D_801478E4 lies inside D_801477D0's places; its entries 0x17 to 0x1A are the table's kindTexts. */
            s32 kindText = kind - 0x17;
            func_8013AB54_ovl5(1, 0x21, 275, 218, 8, 16, D_801477D0.kindTexts[kindText], 5, -1, -1);
#else
            func_8013AB54_ovl5(1, 0x21, 275, 218, 8, 16, D_801478E4[kind], 5, -1, -1);
#endif
            func_801409D4_ovl5(1, 0x20, 0, 0x8005, 0, 0);
            func_801409D4_ovl5(1, 0x21, 0, 0x8005, 0, 0);
        }
    } else {
        if (func_801409D4_ovl5(1, 0x20, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, 0x20, 0, 0x80, 0, 0);
            func_801409D4_ovl5(1, 0x21, 0, 0x80, 0, 0);
        }
        kind = 0;
    }
    D_801502F4 = kind;
    if ((arg0->unk4.pressed & 2) && D_80150458 < 0) {
        if (kind != 0) {
            s32 n;
            s32 part;

            *arg0->unk4C0 = D_801475E0[D_80150420][arg0->unk18->unk0];
            D_80150458 = 5;
            n = 0;
            part = 0;
            switch (kind) {
            case 0x17:
                arg0->unk4BC->parts.p[11] = arg0->unk4BC->parts.p[12];
                part = arg0->unk4BC->parts.b[11 * 3];
                D_8015042C[0] = D_8015042C[1];
                D_80150434[0] = D_80150434[1];
                break;
            case 0x18:
                arg0->unk4BC->parts.p[12] = arg0->unk4BC->parts.p[11];
                part = arg0->unk4BC->parts.b[12 * 3];
                D_8015042C[1] = D_8015042C[0];
                D_80150434[1] = D_80150434[0];
                n = 1;
                break;
            case 0x19:
                arg0->unk4BC->parts.p[14] = arg0->unk4BC->parts.p[15];
                part = arg0->unk4BC->parts.b[14 * 3];
                D_8015042C[0] = D_8015042C[1];
                D_80150434[0] = D_80150434[1];
                break;
            case 0x1A:
                arg0->unk4BC->parts.p[15] = arg0->unk4BC->parts.p[14];
                part = arg0->unk4BC->parts.b[15 * 3];
                D_8015042C[1] = D_8015042C[0];
                D_80150434[1] = D_80150434[0];
                n = 1;
                break;
            }
            func_8011BE74_ovl5(kind, part, item);
            func_80036AD0(text, D_8014BDC4, item + 3);
#ifdef TARGET_PC
            /* PC: func_8013B0D8_ovl5 takes the text as a u8 * (port_decls.h); these are chars. */
            func_8013B0D8_ovl5(1, n + 0x17, 160, n * 40 + 85, 10, 12, (u8 *)text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, n * 2 + 0x12, -1);
#else
            func_8013B0D8_ovl5(1, n + 0x17, 160, n * 40 + 85, 10, 12, text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, n * 2 + 0x12, -1);
#endif
            func_801409D4_ovl5(1, n + 0x17, 0, 0x8005, 0, 0);
            D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
            func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
            return;
        }
    }
    if (D_80150424 == 0) {
        D_80150414 = D_8014748C[D_80150420][arg0->unk18->unk0];
        if (D_80150448 != 0) {
            D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
            func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
            while (((D_80150414 == 0x1B || D_80150414 == 0x1C) && !(D_8015043C & 1)) ||
                   (D_80150414 == 0x1D && !(D_8015043C & 2))) {
                arg0->unk18->unk0--;
                D_80150414 = D_8014748C[D_80150420][arg0->unk18->unk0];
            }
            D_80150448 = 0;
            return;
        }
        old = arg0->unk18->unk0;
        if ((arg0->unk4.pressed & 0x8000) && D_80150458 < 0 && arg0->unk4BC->unk2FC == 0) {
            if (D_80150414 == 0x1B || D_80150414 == 0x1C || D_80150414 == 0x1D) {
                bzero(&arg0->unk4, sizeof(Input));
                arg0->unk4.repeat2 |= 0x400;
            }
        }
        if (D_80150449 != 0) {
            bzero(&arg0->unk4, sizeof(Input));
            arg0->unk4.repeat2 |= 0x400;
            D_80150449 = 0;
        }
        if (arg0->unk4.pressed & 0x1000) {
            bzero(&arg0->unk4, sizeof(Input));
            for (i = 0; i < 5; i++) {
                if (*(D_8014748C[D_80150420] + i) == 0x1E) {   /* not [..][i]: the ROM adds the base last */
                    arg0->unk18->unk0 = i;
                    break;
                }
            }
        }
        if ((arg0->unk4.repeat2 & 0x400) && D_80150458 < 0 && arg0->unk4BC->unk2FC == 0) {
            do {
                if (++arg0->unk18->unk0 >= D_80150318) {
                    arg0->unk18->unk0 = 0;
                }
                D_80150414 = D_8014748C[D_80150420][arg0->unk18->unk0];
            } while (((D_80150414 == 0x1B || D_80150414 == 0x1C) && !(D_8015043C & 1)) ||
                     (D_80150414 == 0x1D && !(D_8015043C & 2)) || (D_80150414 == 0x16 && blocked));
            dir = 2;
        }
        if ((arg0->unk4.repeat2 & 0x800) && D_80150458 < 0 && arg0->unk4BC->unk2FC == 0) {
            do {
                if (--arg0->unk18->unk0 < 0) {
                    arg0->unk18->unk0 = D_80150318 - 1;
                }
                D_80150414 = D_8014748C[D_80150420][arg0->unk18->unk0];
            } while (((D_80150414 == 0x1B || D_80150414 == 0x1C) && !(D_8015043C & 1)) ||
                     (D_80150414 == 0x1D && !(D_8015043C & 2)) || (D_80150414 == 0x16 && blocked));
            dir = 0;
        }
        if (arg0->unk18->unk0 != old) {
            s32 row;
            s32 k;

            func_80108548_ovl5(0x401, 0x80);
            a.n = 1;
            if (D_80150414 == 0x1E) {
                a.x = 62.0f;
            } else if (D_80150414 == 0x1B || D_80150414 == 0x1C || D_80150414 == 0x1D) {
                a.x = 80.0f;
            } else {
                a.x = 70.0f;
            }
            a.y = arg0->unk18->unk0 * 20 + 85;
#ifdef TARGET_PC
            /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
             * the addresses pass whole. */
            func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
            func_8011AF2C_ovl5(a.x, (s32)a.y - 7, 0, dir);
            func_8011AF2C_ovl5(a.x, (s32)a.y + 6, 0, dir);
            func_8011AF2C_ovl5((s32)a.x - 50, a.y, 1, dir);
            func_8011AF2C_ovl5((s32)a.x + 51, a.y, 1, dir);
            row = arg0->unk18->unk0;
            do {
                k = D_8014748C[D_80150420][row];
                row--;
            } while (k == 0x1B || k == 0x1C || k == 0x1D);
            if (k != 0x1E) {
#ifdef TARGET_PC
                /* PC: the places are the first field of D_801477D0's table. */
                arg0->unk4BC->unk254 = D_801477D0.places[k - 4];
#else
                arg0->unk4BC->unk254 = D_801477D0[k - 4];
#endif
            }
        }
        if (*arg0->unk4C0 != -0x13) {
            *arg0->unk4C0 = D_801475E0[D_80150420][arg0->unk18->unk0];
        }
        if (D_8016D9D8 == 0) {
            if (arg0->unk4.repeat2 & 0x200) {
                switch (D_80150414) {
                case 0x1B:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_8015042C[0] != -1) {
                        if (--D_8015042C[0] < 0) {
                            D_8015042C[0] = 7;
                        }
                    }
                    break;
                case 0x1C:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_8015042C[0] != -1) {
                        if (--D_8015042C[0] < 0) {
                            D_8015042C[0] = 11;
                        }
                    }
                    break;
                case 0x1D:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_8015042C[1] != -1) {
                        if (--D_8015042C[1] < 0) {
                            D_8015042C[1] = 11;
                        }
                    }
                    break;
                }
                func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
            }
            if (arg0->unk4.repeat2 & 0x100) {
                switch (D_80150414) {
                case 0x1B:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_8015042C[0] != -1) {
                        if (++D_8015042C[0] >= 8) {
                            D_8015042C[0] = 0;
                        }
                    }
                    break;
                case 0x1C:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_8015042C[0] != -1) {
                        if (++D_8015042C[0] >= 12) {
                            D_8015042C[0] = 0;
                        }
                    }
                    break;
                case 0x1D:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_8015042C[1] != -1) {
                        if (++D_8015042C[1] >= 12) {
                            D_8015042C[1] = 0;
                        }
                    }
                    break;
                }
                func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
            }
            if (arg0->unk4.pressed & 4) {
                switch (D_80150414) {
                case 0x1C:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_80150434[0] != -1) {
                        if (--D_80150434[0] < 0) {
                            D_80150434[0] = 2;
                        }
                    }
                    break;
                case 0x1D:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_80150434[1] != -1) {
                        if (--D_80150434[1] < 0) {
                            D_80150434[1] = 2;
                        }
                    }
                    break;
                }
                D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
                func_801409D4_ovl5(1, 0x1C, 7, 0xFF, 0, 0);
                func_801409D4_ovl5(1, 0x1D, 7, 0xFF, 0, 0);
            }
            if (arg0->unk4.pressed & 8) {
                switch (D_80150414) {
                case 0x1C:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_80150434[0] != -1) {
                        if (++D_80150434[0] >= 3) {
                            D_80150434[0] = 0;
                        }
                    }
                    break;
                case 0x1D:
                    func_80108548_ovl5(0x404, 0x80);
                    if (D_80150434[1] != -1) {
                        if (++D_80150434[1] >= 3) {
                            D_80150434[1] = 0;
                        }
                    }
                    break;
                }
                D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
                func_801409D4_ovl5(1, 0x1C, 7, 0xFF, 0, 0);
                func_801409D4_ovl5(1, 0x1D, 7, 0xFF, 0, 0);
            }
            for (i = 0; i < 2; i++) {
                col[i] = -1;
                if (D_80150434[i] == -1) {
                    col[i] = D_8015042C[i];
                } else if (D_8015042C[i] == 0) {
                    col[i] = 0;
                } else if (D_8015042C[i] == 11) {
                    col[i] = 31;
                } else {
                    col[i] = D_80150434[i] * 10 + D_8015042C[i];
                }
            }
            if (func_8011C638_ovl5(arg0, D_8015031C, col[0], col[1], D_8015043C)) {
                D_80150458 = 5;
            }
        }
        if (arg0->unk4.pressed & 0x8000) {
            if (D_80150414 == 0x1E) {
                func_80108548_ovl5(0x402, 0x80);
                arg0->unk18 = arg0->unk18->unk4;
            } else if (D_8016D9D8 == 0 && D_80150414 != 0x1B && D_80150414 != 0x1C && D_80150414 != 0x1D &&
                       D_80150414 != -1) {
                s32 idx;

                func_80108548_ovl5(0x402, 0x80);
                idx = D_80150414 - 4;
                if (idx < 0) {
                    idx = 0;
                }
                D_80150428 = &arg0->unk4BC->parts.b[map.v[idx] * 3];
                D_80150410 = *D_80150428;
                func_8011BE74_ovl5(D_80150414, D_80150410, item);
                if (item[0] == 0xFF) {
                    return;
                }
                D_80150418 = item[0];
                func_8011BF94_ovl5(D_80150414, D_80150418, D_80150410, D_8015041C, arg0);
                if (D_80150414 == 4) {
                    func_8011B998_ovl5(D_80150414, -1, item);
                } else if (D_8015041C == 1) {
                    func_8011B998_ovl5(D_80150414, -3, item);
                } else {
                    func_8011B998_ovl5(D_80150414, -4, item);
                }
                D_801502F8 = item[0];
                if (D_801502F8 >= 2) {
                    func_8013B0D8_ovl5(1, 0x19, 65, 105, 10, 12, func_8011B998_ovl5(D_80150414, D_80150418, item), 5, 0, 1,
                                       60, 10, 0x4A10, 0x4A0F, -1, -1);
                    func_801390A8_ovl5(1, 0x1A, 28, 106, 10, 10, 0x49B3, 0x49B2, 0x19, -1, 0x1000);
                    func_801390A8_ovl5(1, 0x1B, 102, 105, 10, 10, 0x49B3, 0x49B2, 0x19, -1, 0x1000);
                    func_801409D4_ovl5(1, 0x1A, 5, 90, 0, 0);
                    func_801409D4_ovl5(1, 0x1B, 5, -90, 0, 0);
                    func_801409D4_ovl5(1, 0x1A, 0x28, 0, 0, 0);
                    func_801409D4_ovl5(1, 0x1B, 0x28, 0, 0, 0);
                    func_801409D4_ovl5(1, 0x19, 0x10, 10, 0, 1);
                }
                for (i = 0; i < D_80150318; i++) {
                    if (i != arg0->unk18->unk0) {
                        func_801409D4_ovl5(1, i + 0x12, 0xF, 5, 0, 1);
                    } else {
                        a.n = 5;
                        a.x = 70.0f;
                        a.y = 85.0f;
#ifdef TARGET_PC
                        /* PC: as above. */
                        func_801409D4_ovl5(1, i + 0x12, 0xB, (intptr_t)&a, 0, 0);
                        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
                        func_801409D4_ovl5(1, i + 0x12, 0xB, &a, 0, 0);
                        func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
                        a.x = 160.0f;
#ifdef TARGET_PC
                        /* PC: as above. */
                        func_801409D4_ovl5(1, (arg0->unk18->unk0 == 0) ? 0x17 : 0x18, 0xB, (intptr_t)&a, 0, 0);
#else
                        func_801409D4_ovl5(1, (arg0->unk18->unk0 == 0) ? 0x17 : 0x18, 0xB, &a, 0, 0);
#endif
                    }
                }
                if (D_8015043C & 1) {
                    func_801409D4_ovl5(1, 0x1E, 0xF, 5, 0, 0);
                }
                if (D_8015043C & 2) {
                    func_801409D4_ovl5(1, 0x1F, 0xF, 5, 0, 0);
                }
                D_80150424 = 1;
            }
        } else if (arg0->unk4.pressed & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            arg0->unk4BC->parts = arg0->unk2B6;
            *arg0->unk4C0 = -0xF;
            arg0->unk18 = arg0->unk18->unk4;
        }
    } else if (D_80150424 == 1) {
        func_8011B998_ovl5(D_80150414, -1, item);
        count = item[0];
        old = func_801458A0_ovl5(6);
        if (arg0->unk4.repeat2 & 0x800) {
            func_801458A0_ovl5(0);
        }
        if (arg0->unk4.repeat2 & 0x400) {
            func_801458A0_ovl5(1);
        }
        if (arg0->unk4.repeat2 & 8) {
            func_801458A0_ovl5(2);
        }
        if (arg0->unk4.repeat2 & 4) {
            func_801458A0_ovl5(3);
        }
        if (*arg0->unk4C0 != -0x13) {
            *arg0->unk4C0 = D_801475E0[D_80150420][arg0->unk18->unk0];
        }
        if (D_801502F8 >= 2) {
            if (arg0->unk4.pressed & 0x220) {
                if (D_80150414 == 4) {
                    func_80116830_ovl5(1);
                    D_801502FC = 0;
                    func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
                    func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
                    D_80150424 = 2;
                    return;
                }
                func_80108548_ovl5(0x401, 0x80);
                do {
                    if (--D_80150418 < 0) {
                        D_80150418 = count - 1;
                    }
                    first = func_8011BB20_ovl5(D_80150414, D_80150418, 0);
                    second = func_8011BB20_ovl5(D_80150414, D_80150418, 1);
                } while ((D_8015041C == 1 && first == 0) || (D_8015041C == 2 && second == 0));
                func_8011BF94_ovl5(D_80150414, D_80150418, -1, D_8015041C, arg0);
                func_8013B0D8_ovl5(1, 0x19, 65, 105, 10, 12, func_8011B998_ovl5(D_80150414, D_80150418, item), 5, 0, 1, 60,
                                   10, 0x4A10, 0x4A0F, -1, -1);
                func_801409D4_ovl5(1, 0x19, 0, 0x8005, 0, 0);
                old = -1;
            }
            if (arg0->unk4.pressed & 0x110) {
                if (D_80150414 == 4) {
                    func_80116830_ovl5(1);
                    D_801502FC = 0;
                    func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
                    func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
                    D_80150424 = 2;
                    return;
                }
                func_80108548_ovl5(0x401, 0x80);
                do {
                    if (++D_80150418 >= count) {
                        D_80150418 = 0;
                    }
                    first = func_8011BB20_ovl5(D_80150414, D_80150418, 0);
                    second = func_8011BB20_ovl5(D_80150414, D_80150418, 1);
                } while ((D_8015041C == 1 && first == 0) || (D_8015041C == 2 && second == 0));
                func_8011BF94_ovl5(D_80150414, D_80150418, -1, D_8015041C, arg0);
                func_8013B0D8_ovl5(1, 0x19, 65, 105, 10, 12, func_8011B998_ovl5(D_80150414, D_80150418, item), 5, 0, 1, 60,
                                   10, 0x4A10, 0x4A0F, -1, -1);
                func_801409D4_ovl5(1, 0x19, 0, 0x8005, 0, 0);
                old = -1;
            }
        }
        if (old != func_801458A0_ovl5(6)) {
            func_8011BBD0_ovl5(D_80150414, D_80150418, func_801458A0_ovl5(6), D_8015041C, item, arg0->unk4DC, arg0->unk4E0);
            *D_80150428 = item[0];
            D_80150458 = 5;
        }
        if ((arg0->unk4.pressed & 0x8000) && D_80150458 < 0 && arg0->unk4BC->unk2FC == 0) {
            s32 n;

            D_80150449 = 1;
            func_80108548_ovl5(0x402, 0x80);
            for (i = 0; i < D_80150318; i++) {
                s32 k = D_8014748C[D_80150420][i];

                if (k != 0x1B && k != 0x1C && k != 0x1D) {
                    if (i != arg0->unk18->unk0) {
                        func_801409D4_ovl5(1, i + 0x12, 0x10, 10, 0, 1);
                    } else {
                        a.n = 5;
                        a.x = 70.0f;
                        a.y = arg0->unk18->unk0 * 20 + 85;
#ifdef TARGET_PC
                        /* PC: as above. */
                        func_801409D4_ovl5(1, i + 0x12, 0xB, (intptr_t)&a, 0, 0);
                        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
                        func_801409D4_ovl5(1, i + 0x12, 0xB, &a, 0, 0);
                        func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
                    }
                }
            }
            D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
            func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
            if (D_801502F8 >= 2) {
                func_801409D4_ovl5(1, 0x19, 0xF, 5, 0, 1);
            }
            func_8011BBD0_ovl5(D_80150414, D_80150418, func_801458A0_ovl5(6), D_8015041C, item, arg0->unk4DC, arg0->unk4E0);
            func_80036AD0(text, D_8014BDC4, item + 2);
            a.n = 5;
            a.x = 160.0f;
            a.y = 85.0f;
            n = (arg0->unk18->unk0 == 0) ? 0x17 : 0x18;
#ifdef TARGET_PC
            /* PC: the text as a u8 *, as above. */
            func_8013B0D8_ovl5(1, n, a.x, a.y, 10, 12, (u8 *)text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, arg0->unk18->unk0 + 0x12, -1);
#else
            func_8013B0D8_ovl5(1, n, a.x, a.y, 10, 12, text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, arg0->unk18->unk0 + 0x12, -1);
#endif
            func_801409D4_ovl5(1, n, 0, 0x8005, 0, 0);
            a.y = arg0->unk18->unk0 * 20 + 85;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, n, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, n, 0xB, &a, 0, 0);
#endif
            func_80145754_ovl5();
            D_80150424 = 0;
        } else if (arg0->unk4.pressed & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            *D_80150428 = D_80150410;
            for (i = 0; i < D_80150318; i++) {
                s32 k = D_8014748C[D_80150420][i];

                if (k != 0x1B && k != 0x1C && k != 0x1D) {
                    if (i != arg0->unk18->unk0) {
                        func_801409D4_ovl5(1, i + 0x12, 0x10, 10, 0, 1);
                    } else {
                        a.n = 5;
                        a.x = 70.0f;
                        a.y = arg0->unk18->unk0 * 20 + 85;
#ifdef TARGET_PC
                        /* PC: as above. */
                        func_801409D4_ovl5(1, i + 0x12, 0xB, (intptr_t)&a, 0, 0);
                        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&a, 0, 0);
#else
                        func_801409D4_ovl5(1, i + 0x12, 0xB, &a, 0, 0);
                        func_801409D4_ovl5(0, 0xA, 0xB, &a, 0, 0);
#endif
                    }
                }
            }
            D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
            func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
            if (D_801502F8 >= 2) {
                func_801409D4_ovl5(1, 0x19, 0xF, 5, 0, 1);
            }
            func_80145754_ovl5();
            a.n = 5;
            a.x = 160.0f;
            a.y = arg0->unk18->unk0 * 20 + 85;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, (arg0->unk18->unk0 == 0) ? 0x17 : 0x18, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, (arg0->unk18->unk0 == 0) ? 0x17 : 0x18, 0xB, &a, 0, 0);
#endif
            D_80150424 = 0;
        }
    } else if (D_80150424 == 2) {
        *arg0->unk4C0 = D_801475E0[D_80150420][arg0->unk18->unk0];
        if ((arg0->unk4.pressed & 0x200) && D_801502FC == 0) {
            func_80108548_ovl5(0x401, 0x80);
            D_801502FC = 1;
            func_801409D4_ovl5(0, 0x48, 0x24, 1, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 0, 0, 0);
        }
        if ((arg0->unk4.pressed & 0x100) && D_801502FC != 0) {
            func_80108548_ovl5(0x401, 0x80);
            D_801502FC = 0;
            func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
        }
        if (arg0->unk4.pressed & 0x8000) {
            if (D_801502FC != 0) {
                s32 n;
                s32 saved;

                func_80108548_ovl5(0x413, 0x80);
                if (D_8015041C == 1) {
                    D_8015041C = 2;
                    saved = arg0->unk4BC->parts.b[20 * 3];
                    func_8001A4A4(-1, 0, &arg0->unk4BC->parts, D_8015041C);
                } else {
                    D_8015041C = 1;
                    saved = arg0->unk4BC->parts.b[20 * 3];
                    func_8001A4A4(-1, 0, &arg0->unk4BC->parts, D_8015041C);
                }
                arg0->unk4BC->parts.b[20 * 3] = saved;
                D_8015042C[0] = 0;
                D_80150418 ^= 1;
                func_8011BF94_ovl5(D_80150414, D_80150418, -1, D_8015041C, arg0);
                func_8013B0D8_ovl5(1, 0x19, 65, 105, 10, 12, func_8011B998_ovl5(D_80150414, D_80150418, item), 5, 0, 1, 60,
                                   10, 0x4A10, 0x4A0F, -1, -1);
                func_801409D4_ovl5(1, 0x19, 0, 0x8005, 0, 0);
                func_8011BBD0_ovl5(D_80150414, D_80150418, func_801458A0_ovl5(6), D_8015041C, item, arg0->unk4DC,
                                   arg0->unk4E0);
                *D_80150428 = item[0];
                D_80150410 = item[0];
                D_80150424 = 1;
                func_8011BBD0_ovl5(D_80150414, D_80150418, func_801458A0_ovl5(6), D_8015041C, item, arg0->unk4DC,
                                   arg0->unk4E0);
                func_80036AD0(text, D_8014BDC4, item + 2);
                a.n = 5;
                a.x = 160.0f;
                a.y = 85.0f;
                n = (arg0->unk18->unk0 == 0) ? 0x17 : 0x18;
#ifdef TARGET_PC
                /* PC: the text as a u8 *, as above. */
                func_8013B0D8_ovl5(1, n, a.x, a.y, 10, 12, (u8 *)text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, arg0->unk18->unk0 + 0x12,
                                   -1);
                func_8013B0D8_ovl5(1, n, a.x, a.y, 10, 12, (u8 *)text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, arg0->unk18->unk0 + 0x12,
                                   -1);
#else
                func_8013B0D8_ovl5(1, n, a.x, a.y, 10, 12, text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, arg0->unk18->unk0 + 0x12,
                                   -1);
                func_8013B0D8_ovl5(1, n, a.x, a.y, 10, 12, text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, arg0->unk18->unk0 + 0x12,
                                   -1);
#endif
                func_801409D4_ovl5(1, n, 0, 0x8005, 0, 0);
                a.y = arg0->unk18->unk0 * 20 + 85;
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, n, 0xB, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, n, 0xB, &a, 0, 0);
#endif
                func_80116830_ovl5(0);
                D_80150424 = 1;
            } else {
                func_80108548_ovl5(0x403, 0x80);
                func_80116830_ovl5(0);
                D_80150424 = 1;
            }
        } else if (arg0->unk4.pressed & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            func_80116830_ovl5(0);
            D_80150424 = 1;
        }
    }
    D_80150448 = 0;
    if (D_80150458 > 0) {
        *arg0->unk4C0 = -0x13;
    }
    arg0->unk4BC->unk254.angle -= arg0->unk4.x * 80.0f;
}

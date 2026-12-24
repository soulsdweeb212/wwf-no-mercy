#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses the addresses of D_801507D0 and D_801507E0
 * for variables of its own; overlay 5's have the mark _ovl5. */
#define D_801507D0 D_801507D0_ovl5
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

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;         /* N64 +0x000 */
    u8 unk4[0xA];     /* N64 +0x004 */
    u16 unkE;         /* N64 +0x00E */
    u8 pad10[0x6];    /* N64 +0x010 */
    u16 unk16;        /* N64 +0x016 */
    List *unk18;      /* N64 +0x018 */
    u8 pad1C[0x470];  /* N64 +0x01C */
    s32 unk258;       /* N64 +0x258 */
    s32 unk25C;       /* N64 +0x25C */
    s32 unk260;       /* N64 +0x260 */
    u8 pad264[0x264]; /* N64 +0x264 */
    s32 *unk4C0;      /* N64 +0x4C0 */
    u8 pad4C4[0x802]; /* N64 +0x4C4 */
    u8 unkCC6;        /* N64 +0xCC6 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk260) == OVL5_SCENE_PC_OFFSET(0x260) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unkCC6) == OVL5_SCENE_PC_OFFSET(0xCC6),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    u8 unk4[0xA];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    List *unk18;
    u8 pad1C[0x23C];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    u8 pad264[0x25C];
    s32 *unk4C0;
    u8 pad4C4[0x802];
    u8 unkCC6;
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

void bzero(void *, s32);
void func_800030F4(void);
u8 *func_8000A830(s32, s32);
u8 *func_8000A888(s32, s32);
u8 *func_8000B530(s32, s32);
void func_8001A4A4(s32, s32, u8 *, s32);
void func_8001A9A0(u8 *, u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(u8 *, u8 *);
#endif
s32 func_8003D7C0(u8 *);
void func_800E31C4_ovl1(s32);
void func_800E3330_ovl1(s32);
void func_800E347C_ovl1(void);
s32 func_800E543C_ovl1(s32);
s32 func_800E58E0_ovl1(s32);
void func_800E66E4_ovl1(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 and func_80124060_ovl5 (groups A and B) */
void func_80108548_ovl5(s32, s32);
void func_80124060_ovl5(Scene *, s32, s32);
#endif
void func_80131710_ovl5(Scene *);
void func_80131848_ovl5(Scene *);
void func_80132F9C_ovl5(Scene *);
void func_80133278_ovl5(Scene *);
void func_801333C0_ovl5(Scene *);
void func_8013364C_ovl5(Scene *);
void func_801350D4_ovl5(s32, s32);
void func_80135168_ovl5(s32, s32);
u8 *func_80136244_ovl5(s32);
u8 func_801362BC_ovl5(s32);
void func_8013655C_ovl5(s32 *, s32);
s32 func_80136C70_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80136C7C_ovl5 */
void func_80136C7C_ovl5(s32, s32);
#endif
s32 func_801386E0_ovl5(Scene *);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
s32 func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s16, s16, s32, s32);
#endif
void func_8013F53C_ovl5(s32, s32, s32, s32, s32, s32, s32, u32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern u8 *D_80147A40; /* "No Data" */
extern u8 D_8014D504[]; /* "No Data" */
extern u8 D_801507D0;
extern u8 D_801507D1;
extern s8 D_801507D3;
extern s32 D_801507D4;
extern s32 D_801507D8;
extern u8 D_801507DC;
extern s32 D_801507E0;
extern s32 D_8016DA2C;

/* Draws the name of the row under the cursor: 9 rows in each of 4 columns. */
#define DRAW_NAME(text, flags, image, palette) \
    if (arg0->unk18->unk0 < 0x12) { \
        func_8013B0D8_ovl5(1, arg0->unk18->unk0 + 3, arg0->unk18->unk0 / 9 * 0x40 + 0x3A, y, 0xA, 0xA, text, flags, 0, 0, 0x40, 0xC, image, palette, -1, -1); \
    } else { \
        func_8013B0D8_ovl5(1, arg0->unk18->unk0 + 3, (arg0->unk18->unk0 - 0x12) / 9 * 0x40 + 0xC6, y, 0xA, 0xA, text, flags, 0, 0, 0x40, 0xC, image, palette, -1, -1); \
    }

/* Record number of list row i (0..0x23) and back. */
#define ROW_TO_ID(i) ((i) < 0x12 ? (i) + 0xA01 : (i) + 0xAEF)
#define ID_TO_ROW(id) ((id) < 0xB01 ? (id) - 0xA01 : (id) - 0xAEF)

/* Update of the superstar list page. D_801507D3 = action (0 edit, 1 copy, 2 swap, 3 delete, 4 save), D_801507D1 = 0 action row, 1 first name, 2 second name. */
void func_801337E0_ovl5(Scene *arg0) {
    Arg a;
    u8 parts[0x3F];
    s32 ids[2];
    u8 *name;
    s32 y;
    s32 i;
    s32 pal;
    s32 id;
    s32 old;
    s32 r;
    s32 err;
    s32 shown;
    u8 *p;

    switch (D_801507E0) {
    case 1:
        func_80131710_ovl5(arg0);
        return;
    case 2:
        func_80131848_ovl5(arg0);
        return;
    case 3:
        func_80132F9C_ovl5(arg0);
        return;
    case 4:
        func_80133278_ovl5(arg0);
        return;
    case 5:
        func_801333C0_ovl5(arg0);
        return;
    case 6:
        func_8013364C_ovl5(arg0);
        return;
    }
    if (func_800E543C_ovl1(0) != 0) {
        func_800E347C_ovl1();
        func_80108548_ovl5(0x403, 0x80);
        D_801507E0 = 3;
        return;
    }
    r = func_801386E0_ovl5(arg0);
    if (r == 1) {
        return;
    }
    if (r == 3) {
        switch (func_80136C70_ovl5()) {
        case -1:
            *func_8000A830(D_801507D4, 0) = 0;
            *func_8000A888(D_801507D4, 0) = 0;
            y = arg0->unk18->unk0 % 9 * 12 + 0x77;
            p = func_8000B530(D_801507D4, 0) + 0x31;
            func_8001AC44(p, parts);
            func_8001A4A4(-1, 0, parts, 1);
            func_8001A9A0(parts, p);
            ids[0] = D_801507D4;
            func_8013655C_ovl5(ids, 1);
            func_800030F4();
            DRAW_NAME(D_8014D504, 5, 0x4A1C, 0x4A1B)
            func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 0, 0x8005, 0, 0);
            return;
        case -5:
            func_801350D4_ovl5(D_801507D8, D_801507D4);
            name = func_8000A888(D_801507D8, 0);
            if (func_8003D7C0(name) == 0) {
                name = D_80147A40;
            }
            y = arg0->unk18->unk0 % 9 * 12 + 0x77;
            func_800030F4();
            DRAW_NAME(name, 0x45, 0x4A1A, 0x4A19)
            func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 0, 0x8005, 0, 0);
            func_801409D4_ovl5(1, 0x32, 0xF, 5, 0, 0);
            D_801507D0 = func_801362BC_ovl5(D_801507D4);
            D_801507D1 = 1;
            return;
        }
    }
    if (D_801507D1 == 0) {
        if ((arg0->unkE & 0x1000) && D_801507D3 == 4) {
            bzero(arg0->unk4, 0x14);
            arg0->unkE |= 0x8000;
        }
        old = D_801507D3;
        if ((arg0->unk16 & 0x100) && ++D_801507D3 >= 5) {
            D_801507D3 = 0;
        }
        if ((arg0->unk16 & 0x200) && --D_801507D3 < 0) {
            D_801507D3 = 4;
        }
        if ((arg0->unkE & 0x1000) && D_801507D3 != 4) {
            D_801507D3 = 4;
        }
        if (D_801507D3 != old) {
            func_80108548_ovl5(0x401, 0x80);
            func_801409D4_ovl5(1, old + 0x27, 8, 0xFF7F7F7F, 0, 0);
            func_801409D4_ovl5(1, D_801507D3 + 0x27, 8, -1, 0, 0);
        }
        if (arg0->unkE & 0x8000) {
            func_80108548_ovl5(0x402, 0x80);
            if (D_801507D3 == 4) {
                for (i = 0xA01; i < 0xA13; i++) {
                    func_800E3330_ovl1(i);
                }
                for (i = 0xB01; i < 0xB13; i++) {
                    func_800E3330_ovl1(i);
                }
                err = func_800E58E0_ovl1(0);
                if (err != 0) {
                    func_80136C7C_ovl5(err, 0);
                    return;
                }
                func_800E31C4_ovl1(0xA01);
                func_800E66E4_ovl1(0);
                D_801507E0 = 3;
                return;
            }
            a.n = D_8016DA2C = 5;
            a.x = 200.0f;
            a.y = 52.0f;
            for (i = 0; i < 5; i++) {
                if (i == D_801507D3) {
#ifdef TARGET_PC
                    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
                     * the addresses pass whole. */
                    func_801409D4_ovl5(1, i + 0x27, 0xB, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, i + 0x27, 0xB, &a, 0, 0);
#endif
                } else {
                    func_801409D4_ovl5(1, i + 0x27, 0xF, 5, 0, 0);
                }
            }
            a.x = 0.0f;
            a.y = 35.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(1, 1, 0xC, (intptr_t)&a, 0, 0);
            func_801409D4_ovl5(1, 2, 0xC, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(1, 1, 0xC, &a, 0, 0);
            func_801409D4_ovl5(1, 2, 0xC, &a, 0, 0);
#endif
            for (i = 0; i < 0x24; i++) {
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, i + 3, 0xC, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, i + 3, 0xC, &a, 0, 0);
#endif
            }
            arg0->unk18->unk0 = 0;
            func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, -1, 0, 0);
            name = func_8000A888(0xA01, 0);
            func_80136244_ovl5(0xA01);
            if (func_8003D7C0(name) == 0) {
                name = D_80147A40;
            }
            if (D_801507D3 == 0 || D_801507D3 == 3) {
                func_8013F53C_ovl5(1, 0x2F, 0xA0, 0x4E, 0xE6, 0xE, 1, 0xFFFFFF, -1, -1);
                func_801409D4_ovl5(1, 0x2F, 0x10, 0xA, 0, 0);
                func_8013AB54_ovl5(1, 0x31, 0x32, 0x48, 0xC, 0xC, name, 9, -1, -1);
                func_801409D4_ovl5(1, 0x31, 0x10, 0xA, 0, 0);
            } else {
                func_8013F53C_ovl5(1, 0x2F, 0xA0, 0x44, 0xE6, 0xE, 1, 0xFF0000, -1, -1);
                func_8013F53C_ovl5(1, 0x30, 0xA0, 0x58, 0xE6, 0xE, 1, 0xC8FF, -1, -1);
                func_801409D4_ovl5(1, 0x2F, 0x10, 0xA, 0, 0);
                func_801409D4_ovl5(1, 0x30, 0x10, 0xA, 0, 0);
                func_8013AB54_ovl5(1, 0x31, 0x32, 0x3E, 0xC, 0xC, name, 9, -1, -1);
                func_801409D4_ovl5(1, 0x31, 8, 0xFFFF0000, 0, 0);
                func_801409D4_ovl5(1, 0x31, 0x10, 0xA, 0, 0);
                func_801390A8_ovl5(1, 0x36, 0xA0, 0x4E, 0x30, 8, 0x49B3, 0x49B2, -1, -1, 0);
                func_801409D4_ovl5(1, 0x36, 0x28, 0, 0, 0);
                func_801409D4_ovl5(1, 0x36, 0x10, 0xA, 0, 0);
            }
            D_801507D0 = func_801362BC_ovl5(0xA01);
            D_801507D1 = 1;
        } else if (arg0->unkE & 0x4000) {
            func_800E347C_ovl1();
            func_80108548_ovl5(0x403, 0x80);
            D_801507E0 = 3;
        }
    } else if (D_801507D1 == 1 || D_801507D1 == 2) {
        old = arg0->unk18->unk0;
        if (arg0->unk16 & 0x400) {
            arg0->unk18->unk0++;
            if (arg0->unk18->unk0 % 9 == 0) {
                arg0->unk18->unk0 -= 9;
            }
        }
        if (arg0->unk16 & 0x800) {
            arg0->unk18->unk0--;
            if ((arg0->unk18->unk0 + 9) % 9 == 8) {
                arg0->unk18->unk0 += 9;
            }
        }
        if (arg0->unk16 & 0x100) {
            arg0->unk18->unk0 += 9;
            if (arg0->unk18->unk0 >= 0x24) {
                arg0->unk18->unk0 -= 0x24;
            }
        }
        if (arg0->unk16 & 0x200) {
            arg0->unk18->unk0 -= 9;
            if (arg0->unk18->unk0 < 0) {
                arg0->unk18->unk0 += 0x24;
            }
        }
        if (arg0->unk18->unk0 != old) {
            func_80108548_ovl5(0x401, 0x80);
            func_800030F4();
            func_801409D4_ovl5(1, old + 3, 8, 0xFF7F7F7F, 0, 0);
            func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, -1, 0, 0);
            shown = ROW_TO_ID(arg0->unk18->unk0);
            name = func_8000A888(shown, 0);
            func_80136244_ovl5(shown);
            D_801507D0 = func_801362BC_ovl5(shown);
            if (func_8003D7C0(name) == 0) {
                name = D_80147A40;
            }
            if (D_801507D1 == 1) {
                if (D_801507D3 == 0 || D_801507D3 == 3) {
                    func_8013AB54_ovl5(1, 0x31, 0x32, 0x48, 0xC, 0xC, name, 9, -1, -1);
                } else {
                    func_8013AB54_ovl5(1, 0x31, 0x32, 0x3E, 0xC, 0xC, name, 9, -1, -1);
                    func_801409D4_ovl5(1, 0x31, 8, 0xFFFF0000, 0, 0);
                }
                func_801409D4_ovl5(1, 0x31, 0, 0x8005, -100, 0);
            } else {
                func_8013AB54_ovl5(1, 0x32, 0x32, 0x52, 0xC, 0xC, name, 9, -1, -1);
                func_801409D4_ovl5(1, 0x32, 8, 0xFF00C8FF, 0, 0);
                func_801409D4_ovl5(1, 0x32, 0, 0x8005, -100, 0);
            }
        }
        if (arg0->unkE & 0x8000) {
            if (D_801507D1 == 1) {
                if (arg0->unk18->unk0 < 0x12) {
                    D_801507D4 = arg0->unk18->unk0 + 0xA01;
                } else {
                    D_801507D4 = arg0->unk18->unk0 + 0xAEF;
                }
                name = func_8000A888(D_801507D4, 0);
                if (func_8003D7C0(name) == 0) {
                    func_80108548_ovl5(0x86, 0x80);
                    return;
                }
                switch (D_801507D3) {
                case 0:
                    func_80108548_ovl5(0x402, 0x80);
                    func_80124060_ovl5(arg0, D_801507D4, 0);
                    *arg0->unk4C0 = -2;
                    arg0->unk258 = D_801507D4;
                    arg0->unk260 = 0;
                    arg0->unk25C = 0;
                    arg0->unkCC6 = 0;
                    func_801409D4_ovl5(1, 0x2F, 0x12, 5, 0, 0);
                    func_801409D4_ovl5(1, 0x30, 0x12, 5, 0, 0);
                    func_801409D4_ovl5(1, 0x31, 0xF, 5, 0, 0);
                    D_801507DC = 1;
                    D_801507E0 = 5;
                    break;
                case 1:
                case 2:
                    func_80108548_ovl5(0x402, 0x80);
                    if (D_801507D0 != 0 && D_801507D3 == 2) {
                        func_80108548_ovl5(0x86, 0x80);
                        return;
                    }
                    func_80136244_ovl5(D_801507D4);
                    if (func_8003D7C0(name) == 0) {
                        name = D_80147A40;
                    }
                    func_8013AB54_ovl5(1, 0x32, 0x32, 0x52, 0xC, 0xC, name, 9, -1, -1);
                    func_801409D4_ovl5(1, 0x32, 8, 0xFF00C8FF, 0, 0);
                    func_801409D4_ovl5(1, 0x32, 0x10, 0xA, 0, 0);
                    D_801507D1 = 2;
                    break;
                case 3:
                    if (D_801507D0 != 0) {
                        func_80108548_ovl5(0x86, 0x80);
                        return;
                    }
                    func_80108548_ovl5(0x402, 0x80);
                    func_80136C7C_ovl5(1, 2);
                    break;
                }
            } else {
                id = ROW_TO_ID(arg0->unk18->unk0);
                if (D_801507D4 == id || D_801507D0 != 0) {
                    func_80108548_ovl5(0x86, 0x80);
                    return;
                }
                D_801507D8 = id;
                func_80108548_ovl5(0x402, 0x80);
                switch (D_801507D3) {
                case 1:
                    if (func_8003D7C0(func_8000A888(D_801507D8, 0)) != 0) {
                        func_80136C7C_ovl5(5, 2);
                        return;
                    }
                    func_801350D4_ovl5(id, D_801507D4);
                    name = func_8000A888(D_801507D8, 0);
                    if (func_8003D7C0(name) == 0) {
                        name = D_80147A40;
                    }
                    y = arg0->unk18->unk0 % 9 * 12 + 0x77;
                    func_800030F4();
                    DRAW_NAME(name, 0x45, 0x4A1A, 0x4A19)
                    func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 0, 0x8005, 0, 0);
                    break;
                case 2:
                    func_80135168_ovl5(D_801507D4, id);
                    name = func_8000A888(id, 0);
                    if (func_8003D7C0(name) == 0) {
                        name = D_80147A40;
                        pal = 2;
                    } else {
                        pal = 0;
                    }
                    y = arg0->unk18->unk0 % 9 * 12 + 0x77;
                    ids[0] = D_801507D4;
                    ids[1] = id;
                    func_8013655C_ovl5(ids, 2);
                    func_800030F4();
                    DRAW_NAME(name, 0x45, pal + 0x4A1A, pal + 0x4A19)
                    func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 0, 0x8005, 0, 0);
                    func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, -1, 0, 0);
                    arg0->unk18->unk0 = ID_TO_ROW(D_801507D4);
                    name = func_8000A888(D_801507D4, 0);
                    if (func_8003D7C0(name) == 0) {
                        name = D_80147A40;
                        pal = 2;
                    } else {
                        pal = 0;
                    }
                    y = arg0->unk18->unk0 % 9 * 12 + 0x77;
                    DRAW_NAME(name, 5, pal + 0x4A1A, pal + 0x4A19)
                    func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 0, 0x8005, 0, 0);
                    func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, 0xFF7F7F7F, 0, 0);
                    arg0->unk18->unk0 = ID_TO_ROW(id);
                    break;
                }
                func_801409D4_ovl5(1, 0x32, 0xF, 5, 0, 0);
                D_801507D0 = func_801362BC_ovl5(D_801507D4);
                D_801507D1 = 1;
            }
        } else if (arg0->unkE & 0x4000) {
            func_80108548_ovl5(0x403, 0x80);
            if (D_801507D1 == 1) {
                a.n = D_8016DA2C = 5;
                a.x = 52.0f;
                a.y = 205.0f;
                for (i = 0; i < 5; i++) {
                    if (i == D_801507D3) {
                        a.x = i * 54 + 52;
#ifdef TARGET_PC
                        /* PC: as above. */
                        func_801409D4_ovl5(1, i + 0x27, 0xB, (intptr_t)&a, 0, 0);
#else
                        func_801409D4_ovl5(1, i + 0x27, 0xB, &a, 0, 0);
#endif
                    } else {
                        func_801409D4_ovl5(1, i + 0x27, 0x10, 0xA, 0, 0);
                    }
                }
                a.x = 0.0f;
                a.y = -35.0f;
#ifdef TARGET_PC
                /* PC: as above. */
                func_801409D4_ovl5(1, 1, 0xC, (intptr_t)&a, 0, 0);
                func_801409D4_ovl5(1, 2, 0xC, (intptr_t)&a, 0, 0);
#else
                func_801409D4_ovl5(1, 1, 0xC, &a, 0, 0);
                func_801409D4_ovl5(1, 2, 0xC, &a, 0, 0);
#endif
                for (i = 0; i < 0x24; i++) {
#ifdef TARGET_PC
                    /* PC: as above. */
                    func_801409D4_ovl5(1, i + 3, 0xC, (intptr_t)&a, 0, 0);
#else
                    func_801409D4_ovl5(1, i + 3, 0xC, &a, 0, 0);
#endif
                }
                func_801409D4_ovl5(1, 0x2F, 0x12, 5, 0, 0);
                func_801409D4_ovl5(1, 0x30, 0x12, 5, 0, 0);
                func_801409D4_ovl5(1, 0x31, 0xF, 5, 0, 0);
                func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, 0xFF7F7F7F, 0, 0);
                func_801409D4_ovl5(1, 0x36, 0x12, 5, 0, 0);
                D_801507D0 = func_801362BC_ovl5(0xFFF);
                D_801507D1 = 0;
            } else {
                func_801409D4_ovl5(1, 0x32, 0xF, 5, 0, 0);
                func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, 0xFF7F7F7F, 0, 0);
                arg0->unk18->unk0 = ID_TO_ROW(D_801507D4);
                func_801409D4_ovl5(1, arg0->unk18->unk0 + 3, 8, -1, 0, 0);
                D_801507D0 = func_801362BC_ovl5(D_801507D4);
                D_801507D1 = 1;
            }
        }
    }
}

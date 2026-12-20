#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Info;

typedef struct {
    Info *unk0;
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's SceneModel, whose node is longer on the PC: its matrix and the fields after the
     * node lie further on. */
    u8 pad8[0x3C];   /* the shape's address, and the node up to its matrix */
    f32 unk24[4][4]; /* N64 +0x24: the node's matrix against its parent */
    u8 pad84[0x84];  /* +0x64: the node's other two matrices, and on the PC its padding */
#else
    u8 pad4[0x20];
    f32 unk24[4][4];
    u8 pad64[0x80];
#endif
    s16 unkE4;
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    u8 unkEE;
    u8 unkEF;
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3;
} Spark;
#ifdef TARGET_PC /* PC: the view's fields lie where SceneModel has them */
_Static_assert(offsetof(Spark, unk24) == offsetof(SceneModel, node.local) &&
                   offsetof(Spark, unkE4) == offsetof(SceneModel, unkE4) &&
                   offsetof(Spark, unkF3) == offsetof(SceneModel, unkF3),
               "Spark is this file's view of SceneModel");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_8011B6A8_ovl2(s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011C274_ovl2, which takes a SceneModelShape * */
void func_8011C274_ovl2(Gfx **, s32, s32 *);
#endif
void func_8011C32C_ovl2(Gfx **);
void func_8011C3E4_ovl2(Gfx **, s32);
void func_8011CB80_ovl2(Gfx **, Spark *, s32);
void func_8011E33C_ovl2(s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801318A0[12]; the other three are its rows 3, 5 and 11 */
extern s32 D_801318A0[][4];
extern s32 D_801318D0[];
extern s32 D_801318F0[];
extern s32 D_80131950[];
#else
#define D_801318D0 (&D_801318A0[3])
#define D_801318F0 (&D_801318A0[5])
#define D_80131950 (&D_801318A0[11])
#endif
extern s16 D_801525B6;
extern s16 D_801525B8;

/* func_8011C440_ovl2 - name: drawSceneModel(gfx, model)
 *
 * Draws a scene model by its kind (its info record's +0x02): models of D_801318A0, sparks, and the extra models
 * D_801318D0, D_801318F0 and D_80131950, some with sounds and quads (func_8011B6A8_ovl2) at chosen frames.
 */
void func_8011C440_ovl2(Gfx **arg0, Spark *arg1) {
    Gfx *g = *arg0;
    s32 n;
    s32 t;
    s32 x;
    s32 y;
    s32 z;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 d;
    s32 c;
    s32 e;

    if (arg1->unkEC >= 0) {
        switch (arg1->unk0->unk0) {
        case 3:
            if (arg1->unkEC < 0x1C) {
                if (arg1->unkEC > 0) {
                    func_8011C274_ovl2(&g, arg1->unkEC, D_801318D0);
                    if (arg1->unkEC < 0x14 && !(arg1->unkEC & 1)) {
                        func_8011E33C_ovl2(8, -2, -2);
                        if (!(arg1->unkEC & 3)) {
                            func_8011B6A8_ovl2(arg1->unkE4, arg1->unkE6, arg1->unkE8, 0, 0x30, 0x20, 0x80, 0x30);
                        }
                    }
                    if (arg1->unkEC == 1) {
                        D_801525B6 = 0x40D;
                    }
                }
            } else {
                arg1->unkEC = -1;
            }
            break;
        case 4:
        case 10:
            t = arg1->unk0->unk3 * 4;
            c = arg1->unkEC;
            n = c - t;
            if (arg1->unk0->unk0 == 4 && n >= 0x2F) {
                arg1->unkEC = -1;
            } else if (arg1->unk0->unk0 == 10 && n >= 0x28) {
                if (D_801525B8 != 0) {
                    arg1->unkEC = -1;
                } else {
                    arg1->unkEC = t;
                }
            } else if (n > 0 && n < 0x2F) {
                func_8011C3E4_ovl2(&g, n);
                if (n < 0x13 && !(n & 3)) {
                    func_8011B6A8_ovl2(arg1->unkE4, arg1->unkE6 + n * 400 / 19, arg1->unkE8, 0, 0x30, 0x20, 0x80, 0x30);
                }
                if (arg1->unkEC == 1) {
                    D_801525B6 = 0x411;
                    func_8011E33C_ovl2(0x20, 0x20, 0x20);
                } else if (n == 0x13) {
                    D_801525B6 = 0x40D;
                    func_8011E33C_ovl2(0x10, 0x10, 0x10);
                }
            }
            break;
        case 5:
            t = arg1->unk0->unk3 * 2;
            c = arg1->unkEC;
            n = c - t;
            if (c >= 0x100) {
                n = c - 0xEC;
            } else if (n == 0x14) {
                arg1->unkEC = t + 8;
                n = 8;
            }
            if (n < 0x1C) {
                if (n > 0) {
                    func_8011C274_ovl2(&g, n, D_801318F0);
                    if (arg1->unkEC == 1) {
                        D_801525B6 = 0x40D;
                    }
                }
            } else {
                arg1->unkEC = -1;
            }
            break;
        case 6:
            if (arg1->unkEC >= 0x24) {
                arg1->unkEC = -1;
            }
            if (arg1->unkEC > 0) {
#ifdef TARGET_PC
                /* PC: the row is a SceneModelShape, which the call takes by its address (the N64's row of four s32
                 * decays to one). */
                func_8011C274_ovl2(&g, arg1->unkEC, &D_801318A0[arg1->unk0->unk0]);
#else
                func_8011C274_ovl2(&g, arg1->unkEC, D_801318A0[arg1->unk0->unk0]);
#endif
                if (arg1->unkEC < 0x14 && !(arg1->unkEC & 1)) {
                    if (!(arg1->unkEC & 3)) {
                        func_8011B6A8_ovl2(arg1->unkE4, arg1->unkE6, arg1->unkE8, 0, 0x30, 0x20, 0x80, 0x30);
                    }
                    func_8011E33C_ovl2(8, -2, -2);
                }
                if (arg1->unkEC == 1) {
                    D_801525B6 = 0x410;
                }
            }
            break;
        case 7:
            if (arg1->unkEC >= 0x24) {
                arg1->unkEC = -1;
            } else if (arg1->unkEC >= 8 && arg1->unkEC < 0x14) {
                arg1->unkEC = 0x14;
            }
            if (arg1->unkEC > 0) {
#ifdef TARGET_PC
                /* PC: the row's address, as above. */
                func_8011C274_ovl2(&g, arg1->unkEC, &D_801318A0[arg1->unk0->unk0]);
#else
                func_8011C274_ovl2(&g, arg1->unkEC, D_801318A0[arg1->unk0->unk0]);
#endif
                if (arg1->unkEC < 0x14 && !(arg1->unkEC & 3)) {
                    func_8011B6A8_ovl2(arg1->unkE4, arg1->unkE6, arg1->unkE8, 0, 0x30, 8, 0x80, 0x30);
                }
            }
            break;
        case 8:
            if (arg1->unkEC < 2) {
                GW(g++, 0xFB000000, (arg1->unkF0 << 24) | (arg1->unkF1 << 16) | (arg1->unkF2 << 8) | arg1->unkF3);
                func_8011CB80_ovl2(&g, arg1, 0);
                if (arg1->unkEC == 1) {
                    func_8011E33C_ovl2(8, 8, 8);
                }
            } else {
                arg1->unkEC = -1;
            }
            break;
        case 9:
            if (arg1->unkEC < 10) {
                if (arg1->unkEC > 0) {
                    y = arg1->unkE6 + (arg1->unkEC - 1) * 128;
                    y2 = y + 0x40;
                    d = (arg1->unkEC - 1) * 192;
                    e = 0x60;
                    z = z2 = arg1->unkE8;
                    switch (arg1->unk0->unk3) {
                    case 0:
                        x = arg1->unkE4 - d;
                        x2 = x - e;
                        break;
                    case 1:
                        x = arg1->unkE4 + d;
                        x2 = x + e;
                        break;
                    case 2:
                        x = x2 = arg1->unkE4;
                        z = z2 - d / 4;
                        z2 = z - e / 4;
                        break;
                    default:
                        x = arg1->unkE4 + d / 3;
                        x2 = x + e / 3;
                        z = arg1->unkE8 - d / 2;
                        z2 = z - e / 2;
                        break;
                    }
                    func_80035D50(arg1->unk24, 0.0f, 0.0f, 0.0f, 1.0f, x, y, z);
                    func_8011C32C_ovl2(&g);
                    func_8011B6A8_ovl2(x, y, z, 1, 0x30, -0x10, 0xA0 - arg1->unkEC * 8, 0);
                    func_8011B6A8_ovl2(x2, y2, z2, 1, 0x30, -0x10, 0x9C - arg1->unkEC * 8, 0);
                    if (arg1->unkEC == 1) {
                        func_8011E33C_ovl2(0x20, 0x20, 0x20);
                        D_801525B6 = 0x411;
                    }
                }
            } else {
                arg1->unkEC = -1;
            }
            break;
        case 11:
            if (arg1->unkEC < 0x2C) {
                if (arg1->unkEC > 0) {
                    func_8011C274_ovl2(&g, arg1->unkEC, D_80131950);
                    if (arg1->unkEC == 1) {
                        func_8011E33C_ovl2(0x40, 0x40, 0x40);
                    }
                    if (arg1->unkEC == 1) {
                        D_801525B6 = 0x410;
                    }
                }
            } else {
                arg1->unkEC = -1;
            }
            break;
        default:
            arg1->unkEC = -1;
            break;
        }
        *arg0 = g;
    }
}

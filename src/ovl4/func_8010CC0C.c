#include "common.h"

typedef struct E {
    char p0[0x14]; s32 st; s32 x18; char p1C[0x4C]; u32 x68; char p6C[0x14]; u16 f80; char p82[0x9E];
    f32 px; f32 py; f32 pz; char p12C[0x22C];
} E;
typedef struct P {
    s32 v0; s32 v4; char p8[4]; u16 uC; s16 sE; char p10[0x14]; s32 v24; char p28[0x20]; s32 v48; char p4C[0x1C];
    f32 f68; char p6C[0x10]; f32 f7C; char p80[0x1C]; s32 v9C; f32 fA0;
} P;
typedef struct S { char p0[0x20]; u16 f20; char p22[0x22]; f32 x44; f32 x48; f32 x4C; } S;
typedef struct B30 { f32 p[6]; f32 x; f32 y; f32 z; f32 q[3]; } B30;
#ifdef TARGET_PC
/* PC: D_8016B248 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016B248 (*(S *)(D_8016AE10 + 0x438))
#else
extern S D_8016B248;
#endif
extern P *D_8015A6F0;
extern E *D_8016B8E8, *D_8016B8EC;
extern const f64 D_80150700, D_80150708, D_80150710, D_80150718;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C */
f32 func_8012ED0C(f32, f32);
#endif
void func_80143B94(s32, B30 *);
void func_800FCEB4(s32);
u16 func_800FD934(void);
void func_8010CC0C(void) {
    B30 buf[2];
    f32 dx, dz, d0;
    S *s = &D_8016B248;
    B30 *b;

    if (!(s->f20 & 0x100)) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->v4) {
    case 0:
        D_8015A6F0->fA0 = 0.0f;
        D_8015A6F0->v4++;
    case 1:
        switch (D_8015A6F0->v24) {
        case 1:
        case 0x2A:
            if ((u32)(D_8016B8E8->st - 0x9E) < 2) {
                D_8015A6F0->fA0 += 1.0f;
            }
            dx = s->x44 - D_8016B8E8->px;
            dz = s->x4C - D_8016B8E8->pz;
            if (func_8012ED0C(dx, dz) > D_80150700) {
                if (func_8012E0F0(dx) > 5.0f) {
                    if (dx < 0.0f) {
                        D_8015A6F0->uC |= 0x200;
                    } else {
                        D_8015A6F0->uC |= 0x100;
                    }
                }
                if (func_8012E0F0(dz) > 5.0f) {
                    if (dz < 0.0f) {
                        D_8015A6F0->uC |= 0x400;
                    } else {
                        D_8015A6F0->uC |= 0x800;
                    }
                }
            } else if (func_8012ED0C(dx, dz) < D_80150708) {
                if (func_8012E0F0(dx) > 5.0f) {
                    if (dx < 0.0f) {
                        D_8015A6F0->uC |= 0x100;
                    } else {
                        D_8015A6F0->uC |= 0x200;
                    }
                }
                if (func_8012E0F0(dz) > 5.0f) {
                    if (dz < 0.0f) {
                        D_8015A6F0->uC |= 0x800;
                    } else {
                        D_8015A6F0->uC |= 0x400;
                    }
                }
            } else {
                D_8015A6F0->v4++;
                return;
            }
            if (D_8016B8E8->x68 >= 100) {
                return;
            }
            if (!(D_8016B8EC[D_8016B8E8->x68].f80 & 0x18)) {
                break;
            }
            if (D_8015A6F0->fA0 > 40.0f) {
                D_8015A6F0->v4 = 5;
                return;
            }
            D_8015A6F0->uC |= 4;
            return;
        }
        break;
    case 2:
        func_80143B94(6, buf);
        d0 = func_8012ED0C(s->x44 + buf[0].x * D_80150710 - D_8016B8E8->px,
                           s->x4C + buf[0].z * D_80150710 - D_8016B8E8->pz);
        dx = func_8012ED0C(s->x44 + buf[1].x * D_80150710 - D_8016B8E8->px,
                           s->x4C + buf[1].z * D_80150710 - D_8016B8E8->pz);
        D_8015A6F0->v9C = (d0 < dx) ? 0 : 1;
        D_8015A6F0->fA0 = 0.0f;
        D_8015A6F0->v4++;
    case 3:
        switch (D_8015A6F0->v24) {
        case 1:
        case 2:
        case 0x2A:
            if ((u32)(D_8016B8E8->st - 0x9E) < 2) {
                D_8015A6F0->fA0 += 1.0f;
            }
            if (D_8015A6F0->v9C >= 2) {
                break;
            }
            func_80143B94(6, buf);
#ifdef TARGET_PC
            b = &buf[D_8015A6F0->v9C]; /* PC: the N64 adds the offset to the address in a u32, which is too narrow */
#else
            b = (B30 *)(D_8015A6F0->v9C * sizeof(B30) + (u32)buf);
#endif
            dx = s->x44 + b->x * D_80150718 - D_8016B8E8->px;
            dz = s->x4C + b->z * D_80150718 - D_8016B8E8->pz;
            if (func_8012ED0C(dx, dz) < 20.0f) {
                D_8015A6F0->fA0 = 0.0f;
                D_8015A6F0->v9C = 0;
                D_8015A6F0->v4++;
                return;
            }
            if (func_8012E0F0(dx) > 5.0f) {
                if (dx < 0.0f) {
                    D_8015A6F0->uC |= 0x200;
                } else {
                    D_8015A6F0->uC |= 0x100;
                }
            }
            if (func_8012E0F0(dz) > 5.0f) {
                if (dz < 0.0f) {
                    D_8015A6F0->uC |= 0x400;
                } else {
                    D_8015A6F0->uC |= 0x800;
                }
            }
            if (D_8016B8E8->x68 >= 100) {
                return;
            }
            if (!(D_8016B8EC[D_8016B8E8->x68].f80 & 0x18)) {
                break;
            }
            if (D_8015A6F0->fA0 > 40.0f) {
                D_8015A6F0->v9C = 0;
                D_8015A6F0->v4 = 5;
                return;
            }
            D_8015A6F0->uC |= 4;
            return;
        }
        break;
    case 4:
        switch (D_8015A6F0->v24) {
        case 1:
        case 0x2A:
            if (++D_8015A6F0->v9C >= 0x1F) {
                D_8015A6F0->v4 = 5;
                D_8015A6F0->v9C = 0;
                return;
            }
            if ((u32)(D_8016B8E8->st - 0x9E) < 2) {
                D_8015A6F0->fA0 += 1.0f;
            }
            dx = s->x44 - D_8016B8E8->px;
            dz = s->x4C - D_8016B8E8->pz;
            if (dx < 0.0f) {
                D_8015A6F0->uC |= 0x200;
            } else {
                D_8015A6F0->uC |= 0x100;
            }
            if (dz < 0.0f) {
                D_8015A6F0->uC |= 0x400;
            } else {
                D_8015A6F0->uC |= 0x800;
            }
            if (D_8016B8E8->x68 < 100) {
                if (D_8016B8EC[D_8016B8E8->x68].f80 & 0x18) {
                    if (D_8015A6F0->fA0 > 40.0f) {
                        D_8015A6F0->v4 = 5;
                        D_8015A6F0->v9C = 0;
                        return;
                    }
                    D_8015A6F0->uC |= 4;
                } else {
                    func_800FCEB4(0);
                }
            }
            D_8015A6F0->sE = 8;
            return;
        }
        break;
    case 5:
        if (++D_8015A6F0->v9C >= 0x1F) {
            break;
        }
        if (D_8015A6F0->v48 != 0xF) {
            break;
        }
        if (D_8015A6F0->f68 > D_8015A6F0->f7C) {
            D_8015A6F0->uC = func_800FD934();
            return;
        }
        D_8015A6F0->v4++;
        return;
    case 6:
        D_8015A6F0->uC = 0x10;
        D_8015A6F0->v4++;
        return;
    case 7:
        if (D_8016B8E8->st != 0x38) {
            break;
        }
        if (D_8016B8E8->x18 < 4) {
            D_8015A6F0->uC = 0x10;
        }
        return;
    }
    func_800FCEB4(0);
}

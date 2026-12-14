#include "common.h"

typedef struct U354 { char p[0x28]; u16 u28; } U354;
typedef struct E {
    s32 x0; char p4[4]; s32 x8; s32 xC; char p10[4]; s32 st; s32 x18; char p1C[0x20]; s32 x3C; char p40[0x30];
    u32 x70; u32 x74; char p78[8]; u16 u80; u16 u82; u16 u84; char p86[4]; u16 u8A; char p8C[2]; u16 u8E;
    char p90[0xE]; s16 id; char pA0[0x12]; s16 hB2; char pB4[0x2F]; s8 bE3; char pE4[5]; u8 bE9; char pEA[2];
    u8 bEC; char pED; u8 bEE; char pEF[7]; u8 bF6; u8 bF7; char pF8[0x28]; f32 pos[3]; char p12C[0x205];
    s8 b331; char p332[5]; s8 b337; char p338[0x1C]; SLOT_OF(U354) p354;
} E;
typedef struct B4 { char p[0xB4]; } B4;
extern E D_80159990[];
#ifdef TARGET_PC
/* PC: D_80166804 names a place 100 rows before the records at D_8016AE10, whose numbers start at 100. On the PC the
 * two would be separate variables, so the PC counts from the records. */
extern u8 D_8016AE10[];
#define D_80166804 ((B4 *)((uptr)D_8016AE10 - 0x460C))
#else
extern B4 D_80166804[];
#endif
extern s16 D_801468A0[], D_80146980[], D_80146910[], D_80146920[], D_80146900[], D_80146924[];
extern s16 D_80146938[], D_80146948[], D_80146928[], D_8014694C[], D_80146968[], D_80146978[], D_80146950[], D_8014697C[];
#ifdef TARGET_PC
/* PC: D_80146898 names an address before the object at D_801468A0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern s16 D_801468E8[], D_801468F8[], D_801468FC[];
#define D_80146898 ((s16 (*)[8])((uptr)D_801468A0 - 0x8))
#else
extern s16 D_801468E8[], D_801468F8[], D_80146898[][8], D_801468FC[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(void *, void *);
#endif
void func_8012EAC4(s32, f32, f32 *);
void func_80141D70(s32, s32, f32 *);
void func_80141880(E *, s32);
void func_8012265C(E *, E *, s32);
void func_800EC8EC(E *, E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(E *, s32);
#endif
s32 func_8012201C(E *, E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(E *, s32);
#endif
void func_800EB730(E *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FFC and func_801445F8 */
s32 func_80132FFC(E *, s32, s32, s32);
void func_801445F8(s16, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(E *, E *, s32);
#endif
void func_80122480(E *, E *);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801227A4 */
s32 func_801227A4(E *, E *, E *, s32);
#endif
void func_80122AB0(E *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 */
s32 func_801128C8(E *, s32, s32);
#endif
s32 func_8011CD3C(E *);
s32 func_8012DFF4(void);

void func_80121330(E *a, s32 idx, u32 flags) {
    f32 buf[4];
    E *e;
    s32 k;
    u32 f;
    u32 t74;
    u32 m;
    u32 v;
    s32 i, r;
    s32 j, r2;
    s16 *tbl;

    if (idx >= 100) {
        s32 t;
        t = (flags & 0x4418) ? 4 : 5;
        if (flags & 0x106) t = 6;
        if (flags & 0x200) {
            t = 7;
            if (a->st == 0x27) t = 8;
        }
        func_8012EAC4(func_8012EA9C(a->pos, &D_80166804[idx]), 1.0f, buf);
        func_80141D70(idx - 100, t, buf);
        return;
    }
    e = &D_80159990[idx];
    if ((e->u80 & 0xC0) && !(e->u80 & 0x200)) return;
    if (e->bF6 & 5) return;
    a->bE3 = 0;
    e->x0 = a->id;
    if (a->xC != e->id) e->x8 = a->id;
    e->x70 = flags;
    e->x74 = 0;
    func_80141880(e, 0);
    if (e->x70 & 0x100000) {
        func_8012265C(a, e, 1);
        e->x74 |= 0x4000000;
    } else {
        func_8012265C(a, e, 0);
        func_800EC8EC(a, e);
    }
    switch (e->b331) {
    case 0: e->x74 |= 0x100000; break;
    case 1: e->x74 |= 0x200000; break;
    case 2: case 5: e->x74 |= 0x400000; break;
    case 6: e->x74 |= 0x1000000; break;
    default: e->x74 |= 0x800000; break;
    }
    switch (e->st) {
    case 0x1B:
        func_8011D05C(e, -10);
        break;
    case 0x4C:
        if (e->bE9 & 1) break;
        if (e->hB2 < 3 && func_8012201C(e, a)) return;
        if (e->x70 & 0x100600) break;
        if (e->u8A & 2) break;
        if ((e->x70 & 0x40) && (e->u82 & 0x10)) break;
        func_800EB6D4(e, 0x4D);
        if (!(e->u82 & 8)) return;
        e->x18 = 4;
        return;
    case 0x4D:
        if (e->bE9 & 1) break;
        if (e->x70 & 0x100600) break;
        if (e->u8A & 2) break;
        if (!(e->x70 & 0x40)) return;
        if (!(e->u82 & 0x10)) return;
        break;
    case 0x18:
        if (e->bEC & 1) e->x70 |= 0x20000;
        break;
    case 0x34:
        e->x70 |= 0x40000;
        break;
    case 0x17:
        e->x70 |= 0x80000;
        break;
    case 0x32:
    case 0x33:
    case 0x35:
        if (func_80132FFC(e, 0, 0, 2) && func_8012201C(e, a)) return;
        break;
    case 0xC1:
        e->x70 |= 0x400000;
        break;
    case 9:
        if ((e->x70 & 0x360B) && (a->u82 & 1)) return;
        break;
    }
    if (e->x70 & 0x100600) {
        if (e->x70 & 0x600) func_801445F8(a->id, a->x3C, 0);
        k = 2;
    } else {
        k = 0;
    }
    func_800EC990(a, e, k);
    a->u8E &= ~0x40;
    if (e->x70 & 0x100600) func_80122480(a, e);
    if (e->u82 & 8) {
        func_800EB730(e, 0xB2);
        if (!(e->x70 & 0x61)) e->u84 |= 1;
        if (e->x70 & 0x4418) e->u84 |= 2;
        if ((e->x70 & 0x200) && a->st == 0x27) e->u84 |= 2;
        return;
    }
    if (e->u82 & 0x400) {
        if (e->x70 & 0x800000) a->bF7 |= 2;
        return;
    }
    if (e->u82 & 2) {
        u32 bits = 0;
        if (e->x70 & 1) bits = func_8012E040(700) ? 0x200 : 0x400;
        if (e->x70 & 0xE0) bits = func_8012E040(800) ? 0x200 : 0x400;
        if (e->x70 & 0x100306) bits = 0x400;
        if (e->x70 & 0x4418) bits = (a->u82 & 4) ? 0x400 : 0x800;
        if (bits == 0) bits = 0x400;
        e->x74 |= bits;
        func_800EB730(e, 0x2D);
        return;
    }
    if (!(e->x70 & 0x140000) && func_801227A4(a, a, e, 0)) return;
    if (!(e->x70 & 0x100000)) {
        if (++e->bE3 >= 5) e->bE3 = 4;
    }
    func_80122AB0(e, 0);
    if ((e->x70 & 0x20010) == 0x20010) e->x74 |= 0x10020;
    if ((e->x70 & 0x10010) == 0x10) {
        if (!(e->x74 & 0x20)) e->x74 |= 0x80;
    }
    if ((e->x70 & 0x44000) == 0x44000) e->x74 |= 2;
    if ((e->x70 & 0x10008) == 8) e->x74 |= 0x80;
    if ((e->x70 & 2) && e->b337) e->x74 |= 0x8000;
    if (e->x70 & 0x8000) {
        e->x74 |= 0x40;
        if (func_8012E040(500)) e->x74 |= 0x10000;
    }
    if ((e->x70 & 0x70400) == 0x400) e->x74 |= 0x100;
    f = e->x70;
    if (f & 0x1000) {
        if (f & 0x20000) e->x74 |= 0x10;
        else e->x70 = (f & ~0x1000) | 1;
        f = e->x70;
    }
    if (f & 0x2000) {
        if (f & 0x40000) e->x74 |= 1;
        else e->x70 = (f & ~0x2000) | 1;
    }
    f = e->x70;
    if (f & 0x80000) {
        if (f & 0x20) {
            e->x70 = f & ~0x80000;
        } else if (!(f & 1) || func_801128C8(e, 0, 0x12)) {
            func_800EB6D4(e, 0x70);
            e->u84 |= 1;
            return;
        } else {
            func_800EB6D4(e, 0x17);
            e->x18 = 6;
            return;
        }
    }
    t74 = e->x74;
    if (t74 & 0x10000) {
        func_800EB730(e, 0x35);
        return;
    }
    if (e->x70 & 0x20000) {
        e->x74 = t74 | 4;
        if (e->x70 & 0x20) e->x74 = t74 | 0xC;
    }
    if ((e->x70 & 0x40000) && !(e->x74 & 1)) e->x74 |= 2;
    f = e->x70;
    if ((f & 0x400000) && (SLOT_PTR(U354, e->p354)->u28 & 4)) {
        if (f & 1) e->x74 |= 0x2000;
        else e->x74 |= 0x4000;
        e->x18 = 4;
        return;
    }
    m = e->x74;
    if (!(m & 0x81F7)) {
        v = e->x70;
        if (v & 0x4418) {
            if ((v & 0x100) && e->b331 == 4) {
                e->x74 = m | 0x40000;
            } else {
                e->x74 |= 0x20000;
            }
        } else if (e->b331 == 4) {
            e->x74 = m | 0x40000;
        } else if (v & 0x1000000) {
            if (a->bEE & 4) {
                if (func_8012E040(300)) {
                    e->x74 |= 0x40000;
                } else if (!func_8012E040(850)) {
                    e->x74 |= 0x20000;
                } else {
                    e->x74 |= 0x10000;
                    func_800EB730(e, 0x35);
                    return;
                }
            } else if (func_8012E040(800)) {
                e->x74 |= 0x40000;
            } else {
                e->x74 |= 0x10000;
                func_800EB730(e, 0x35);
                return;
            }
        } else {
            r = func_8011CD3C(e);
            for (i = 0; i < 4; i++) {
                if (r >= D_801468A0[i]) break;
            }
            v = e->x70;
            if (v & 0x40) {
                tbl = &D_80146980[i * 2];
            } else if (e->u80 & 0x20) {
                if (v & 0x100202) tbl = &D_80146910[i * 2];
                else if (v & 4) tbl = D_80146920;
                else if (v & 1) tbl = &D_80146900[i * 2];
                else tbl = D_80146924;
            } else if (e->st == 0x33) {
                if (v & 0x100202) tbl = &D_80146938[i * 2];
                else if (v & 4) tbl = D_80146948;
                else if (v & 1) tbl = &D_80146928[i * 2];
                else tbl = D_8014694C;
            } else if (e->st == 0x32) {
                if (v & 0x100202) tbl = &D_80146968[i * 2];
                else if (v & 4) tbl = D_80146978;
                else if (v & 1) tbl = &D_80146950[i * 3];
                else tbl = D_8014697C;
            } else {
                if (v & 0x100202) tbl = &D_801468E8[i * 2];
                else if (v & 4) tbl = D_801468F8;
                else if (v & 1) tbl = &D_80146898[e->bE3][i * 2];
                else tbl = D_801468FC;
            }
            r2 = func_8012DFF4();
            for (j = 0; j < 4; j++) {
                if (tbl[j] >= r2) break;
                r2 -= tbl[j];
            }
            j += (e->x70 & 0x100306) != 0;
            switch (j) {
            case 0:
                e->x74 |= 0x40000;
                break;
            case 1:
                e->x74 |= 0x10000;
                func_800EB730(e, 0x35);
                return;
            case 2:
                e->x74 |= 0x20000;
                break;
            }
        }
    }
    func_800EB730(e, 0x2D);
}

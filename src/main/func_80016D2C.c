#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port_decls.h's, which are larger than on the N64. */
typedef MeshRing S24;
typedef TexPart S14;
typedef MeshPart S10;
#else
typedef struct { char pad[0x24]; } S24;
typedef struct { char pad[0x14]; } S14;
typedef struct { char pad[0x10]; } S10;
#endif
typedef struct { S10 a[5]; } S50;
typedef struct { S50 a[2]; } SA0;
typedef struct { S10 a[11]; } SB0;
#ifndef TARGET_PC /* on PC, port_decls.h declares the array of these records */
typedef struct { char pad[0xDC]; } SDC;
#endif
typedef struct { char pad[0x34]; } S34;
typedef struct { char pad[0x270]; } S270;
extern s32 D_800484EC;
extern s8 D_80048470[];
extern s8 *D_800484CC[];
extern s8 D_800484DC[];
extern s8 D_800484E0[];
extern s16 D_80070D0A[];
extern s16 D_80076264[];
extern s8 D_80076588[];
extern s8 D_80076590[4][4];
#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays, whose records are larger than on the N64 */
extern S24 D_800765A0[4][4];
extern S14 D_800767E0[4][4];
extern SA0 D_800768D0[];
extern SB0 D_80076A50[];
extern S10 D_80076BC0[4][4];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays, whose records are larger than on the N64 */
extern SDC D_80091CC0[4][28];
extern S34 D_800A4050[4][28];
#endif
#ifndef TARGET_PC /* on PC, D_800A8BD4 is byte 0x254 of D_800A8980's first row (port_decls.h) */
extern u8 D_800A8BD4[4][0x270];
#endif
void func_8000DEC4(void *, void *, void *, void *);
void func_8000E014(void *, void *, void *);
void func_8000CAF8(void *, s32, s32, s32, s32, s32, s32);

void func_80016D2C(void) {
    s16 i;
    u32 j;
    s8 t;
    s8 v;
    S10 *p;
    S10 *r;
    SA0 *q;
    SB0 *b;
    S24 *a;
    S14 *d;

    if (D_800484EC != 0) {
        for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
            if (D_800A8980[i][0x254] & 8) {
#else
            if (D_800A8BD4[i][0] & 8) {
#endif
                continue;
            }
            t = D_80076588[i];
            for (j = 0; j < 4; j++) {
                v = D_800484CC[j][t];
                if (v != D_80076590[i][j]) {
                    D_80076590[i][j] = v;
                    if (v != 0) {
                        if (j & 1) {
#ifdef TARGET_PC
                            /* PC: D_80076A50 lies one record before D_80076A60, and D_800768D0 one row of five before
                             * D_80076920: v counts from 1. */
                            (void)b;
                            p = &D_80076A60[D_800484DC[j]][v - 1];
#else
                            b = &D_80076A50[D_800484DC[j]];
                            p = b->a + v;
#endif
                        } else {
#ifdef TARGET_PC
                            (void)q;
                            r = D_80076920[D_800484DC[j]][v - 1];
#else
                            q = &D_800768D0[D_800484DC[j]];
                            r = q->a[v].a;
#endif
                            p = r + D_80048470[D_80070D0A[i]];
                        }
                        d = &D_800767E0[i][j];
                        a = &D_800765A0[i][j];
                        func_8000DEC4(a, &D_80091CC0[i][D_800484E0[j]], p, d);
                    } else {
                        func_8000E014(&D_80091CC0[i][D_800484E0[j]], &D_800A4050[i][D_800484E0[j]], &D_80076BC0[i][j]);
                    }
                }
            }
            if (t == 0x13) {
                if (D_80076264[i] == 6 || D_80076264[i] == 8) {
                    func_8000CAF8(&D_800A4050[i][16], 7, 6, 0xC0, 0x20, 0, 0);
                    func_8000CAF8(&D_800A4050[i][17], 9, 8, 0xC0, 0x20, 0, 0);
                    func_8000CAF8(&D_800A4050[i][18], 9, 8, 0xC0, 0x20, 0, 0);
#ifdef TARGET_PC
                    D_800A8980[i][0x254] |= 8;
#else
                    D_800A8BD4[i][0] |= 8;
#endif
                }
            }
        }
    }
}

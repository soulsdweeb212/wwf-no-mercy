#include "common.h"

typedef struct {
    s8 unk0;
    s8 pad1[8];
    s8 unk9;
    s8 unkA;
    s8 unkB;
    s8 unkC;
    s8 padD[2];
    s8 unkF;
    s8 pad10[2];
    s8 unk12;
    s8 unk13;
    s8 pad14;
    s8 unk15;
    s8 pad16[2];
    s8 unk18;
    s8 pad19[2];
    s8 unk1B;
    s8 pad1C[0x1A];
    s8 unk36;
    s8 unk37;
} Attire;
typedef struct {
    char pad0[0xA0];
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    char padA6[0x254 - 0xA6];
    u8 unk254;
    s8 unk255;
    char pad256[0x270 - 0x256];
} Player;
typedef struct { s16 a; s16 b; s16 c; } TexIdx;
typedef struct { char pad[0x5B0]; } S5B0;
typedef struct { char pad[0x1810]; } S1810;
typedef struct { char pad[0x10]; } S10;

extern u8 D_8004803C[];
extern TexIdx D_80048040[];
extern u16 D_80048A48[];
#ifndef TARGET_PC /* on PC, the byte is taken from D_80048A48 */
extern s8 D_80048A49[][2];
#endif
extern s16 D_80070D0A[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80070D20 */
extern S10 D_80070D20[];
#endif
extern u8 D_80076CF0[];
#ifndef TARGET_PC /* on PC, the code uses port_decls.h's D_80091CC0: D_80092E0C is the matrix local of [0][20] */
extern S1810 D_80092E0C[];
#endif
extern u8 D_80097FD8;
#ifndef TARGET_PC /* on PC, the code uses port_decls.h's D_800A4050 */
extern S5B0 D_800A4460[];
#endif
#ifdef TARGET_PC
/* PC: port_decls.h declares D_800A8980, whose records hold no address and have the N64's layout. The name inside the
 * macro is that array. */
#define D_800A8980 ((Player *)D_800A8980)
#else
extern Player D_800A8980[];
#endif

void func_8001092C(void *);
void func_80010A50(s32, void *, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010C84 */
void func_80010C84(s32, void *, s32);
#endif
void func_80011528(s32, s8);
void func_80011FB8(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80013F48 */
void func_80013F48(s32, s16);
#endif
void func_80015D8C(void *, s32);
void func_80018A3C(Attire *, void *);
void func_80038A00(void *, f32, f32, f32);

void func_800148F0(s16 arg0, Attire *x, s16 arg2) {
    s32 idx = 0;
    u32 i;
    s32 n;
    s32 pad[2];

    if (x != NULL) {
        func_8001092C(&D_80070D20[arg0]);
        func_80018A3C(x, &D_800A8980[arg0]);
        if (D_80097FD8 == 3) {
            for (i = 0; i < 2; i++) {
                if (x->unkF == D_8004803C[i]) {
                    idx = i;
                    if (idx == 0) {
                        if (x->unk9 == 0 && x->unkA == 0 && x->unkB == 0 && D_800A8980[arg0].unk255 == 0 && x->unkC == 1 && x->unk12 == 8 && x->unk13 == 5 && x->unk15 == 5 && x->unk18 == 3 && x->unk1B == 0 && x->unk36 == 0 && x->unk37 == 0) {
                            D_800A8980[arg0].unk254 |= 2;
                            break;
                        }
                    } else {
                        if (x->unk9 == 0x11 && x->unkA == 0 && x->unkB == 0 && D_800A8980[arg0].unk255 == 3 && x->unkC == 5 && x->unk12 == 8 && x->unk13 == 5 && x->unk15 == 8 && x->unk18 == 12 && x->unk1B == 0 && x->unk36 == 0 && x->unk37 == 0) {
                            D_800A8980[arg0].unk254 |= 2;
                            break;
                        }
                    }
                }
            }
            if (D_800A8980[arg0].unk254 & 2) {
                D_800A8980[arg0].unkA0 = D_80048040[idx].c;
                D_800A8980[arg0].unkA4 = D_80048040[idx].a;
                D_800A8980[arg0].unkA2 = D_80048040[idx].a + 1;
            }
        }
        n = arg0;
        func_80015D8C(&D_800A8980[n], n);
        func_80011FB8(n);
        func_80013F48(n, arg2);
#ifdef TARGET_PC
        /* PC: D_80048A49 is the second byte of D_80048A48, which holds the low byte of each entry on the N64. */
        func_80011528(n, (s8)D_80048A48[x->unk0]);
#else
        func_80011528(n, D_80048A49[x->unk0][0]);
#endif
        D_80070D0A[n] = D_80048A48[x->unk0];
        if (D_80097FD8 == 3) {
            if (D_800A8980[n].unk254 & 2) {
#ifdef TARGET_PC
                /* PC: D_800A4460 is D_800A4050[0][20], whose records are larger than on the N64. */
                func_80010A50(n, &D_800A4050[n][20], D_80048040[idx].b, D_80048040[idx].c);
#else
                func_80010A50(n, &D_800A4460[n], D_80048040[idx].b, D_80048040[idx].c);
#endif
#ifdef TARGET_PC
                func_80038A00(D_80091CC0[n][20].local, 0.025f, 0.025f, 0.025f);
                func_80010C84(n, &D_800A4050[n][20], 0.0f);
#else
                func_80038A00(&D_80092E0C[n], 0.025f, 0.025f, 0.025f);
                func_80010C84(n, &D_800A4460[n], 0);
#endif
                D_80076CF0[n] = 1;
            } else if (D_80076CF0[n] == 1) {
                D_80076CF0[n] = 0;
#ifdef TARGET_PC
                func_80038A00(D_80091CC0[n][20].local, 1.0f, 1.0f, 1.0f);
#else
                func_80038A00(&D_80092E0C[n], 1.0f, 1.0f, 1.0f);
#endif
            }
        }
    }
}

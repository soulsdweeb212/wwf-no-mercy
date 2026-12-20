#include "common.h"

typedef struct {
    u16 unk0[4];
    u16 unk8;
} E80102998;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xC];
    s16 unk114;
} S800A9478;

s32 func_80036110(void);
void func_800E2BC0_ovl1(s32);
void func_800EB9C0_ovl1(s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE3C4_ovl1 */
u8 func_800EE3C4_ovl1(u8, s32);
#endif
#ifdef TARGET_PC
/* PC: func_800EF384_ovl1 takes a u32 second, as its definition does. */
void func_800EF384_ovl1(s32, u32);
#else
void func_800EF384_ovl1(s32, u16);
#endif
void func_8012E670_ovl3(s32);
void func_80135EE8_ovl3(void);
void func_80136CC8_ovl3(s32);
extern s32 D_800457AC;
extern u8 D_8009ED20[];
#ifdef TARGET_PC
/* PC: D_800A10F0 and D_800A10F1 are the bytes at +0xC and +0xD of D_800A10E4, the only variable there (docs/port.md,
 * "Names inside other objects"). */
extern u8 D_800A10E4[];
#define D_800A10F0 D_800A10E4[0xC]
#define D_800A10F1 D_800A10E4[0xD]
#else
extern u8 D_800A10F0;
extern u8 D_800A10F1;
#endif
extern u8 D_800A9358[];
extern S800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: D_800A98E0 is the bytes at +0x18 of overlay 4's D_800A98C8, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern u8 D_800A98C8[];
#define D_800A98E0 (&D_800A98C8[0x18])
#else
extern u8 D_800A98E0[];
#endif
extern u16 D_800BD4D0[];
extern u8 D_800BD5A0;
extern E80102998 D_80102998[];
extern u8 D_80102AE4[];
extern u16 D_80102AF0[];

/* func_800EF478_ovl1 - name: setupAttractDemo(n)
 *
 * Sets up the attract demo's match number n (0 to 0x11; others become 0): a random order of the rows of its group
 * (func_800EB9C0_ovl1), the rule flags by the group, the four entrants (func_800EF384_ovl1), more entrants for group
 * 5, the ring, overlay 3's setup, the place and a random D_800A10F0. Returns n.
 *
 * Worth knowing:
 *   - That this is the attract demo is inferred (in an emulator run, func_800EF384_ovl1 wrote the demo's
 *     entrants).
 */
s32 func_800EF478_ovl1(s32 arg0) {
    s32 arr[16];
    E80102998 *p;
    s32 i;
    s32 j;
    s32 k;

    arg0 = arg0 < 0x12 ? arg0 : 0;
    k = arg0 / 2;
    for (j = 0; j < D_80102AE4[k + 1] - D_80102AE4[k]; j++) {
        arr[j] = D_80102AE4[k] + j;
    }
    func_800EB9C0_ovl1(arr, D_80102AE4[k + 1] - D_80102AE4[k]);
    p = &D_80102998[arr[0]];
    switch (k) {
    case 0:
        D_800A9478.unk104 = 0x42;
        break;
    case 1:
        D_800A9478.unk104 = 1;
        break;
    case 2:
        D_800A9478.unk104 = 0x11;
        break;
    case 3:
        D_800A9478.unk104 = 1;
        break;
    case 4:
        D_800A9478.unk104 = 0x48;
        break;
    case 5:
        D_800A9478.unk104 = 0x20200;
        D_800A9478.unk114 = 0x24;
        func_8012E670_ovl3(0);
        break;
    case 6:
        D_800A9478.unk104 = 2;
        break;
    case 7:
        D_800A9478.unk104 = 4;
        break;
    case 8:
        D_800A9478.unk104 = 8;
        break;
    }
    for (i = 0; i < 4; i++) {
        func_800EF384_ovl1(i, p->unk0[i]);
    }
    if (k == 5) {
        for (j = 4; j < D_800A9478.unk114; j++) {
            D_800BD4D0[j] = D_80102AF0[j] & 0xFFF;
            D_800A9358[j] = D_80102AF0[j] >> 12;
            D_800A98E0[j] = 3;
        }
        D_8009ED20[4] = D_8009ED20[5] = D_8009ED20[6] = D_8009ED20[7] = 0;
        D_800457AC = D_800A9478.unk114;
    }
    func_800E2BC0_ovl1((p->unk8 & 0xF) + 0x2D);
    func_80135EE8_ovl3();
    func_80136CC8_ovl3(0);
    D_800BD5A0 = (p->unk8 & 0xF0) >> 4;
    D_800A10F1 = func_800EE3C4_ovl1(D_800BD5A0, (p->unk8 & 0xF00) >> 8);
    D_800A10F0 = func_80036110() % 6 + 1;
    return arg0;
}

#include "common.h"

typedef struct {
    u8 a[4][0x44];
    u8 sum[4];
} RecA;

typedef struct {
    u8 a[0xD8];
    u8 sum[4];
} RecB;

typedef struct {
    RecA unk0[0x12];
    RecB unk1368[0x12];
    u8 sum[4];
} Save;

#ifndef TARGET_PC /* on PC, port_decls.h declares these four functions */
s32 func_8000B4B8(s32, s32);
s32 func_8000B560(s32);
void func_800E28C8_ovl1(u8 *, s32);
void func_800E2A7C_ovl1(RecB *, s32);
#endif
s32 func_800E4AF0_ovl1(void *, s32);
s32 func_800E4B78_ovl1(u8 *);
void func_800E4BA4_ovl1(void);
void func_800E4BC8_ovl1(void);
s32 func_800E4E6C_ovl1(s32);
s32 func_800E56DC_ovl1(void);
extern s32 D_80104BC8;
extern Save *D_80104BD0;

/* func_800E5744_ovl1 - name: pakLoad(channel)
 *
 * Finds the game's file (func_800E4E6C_ovl1), reads it (func_800E56DC_ovl1) and, when the whole image's checksum
 * holds, unpacks each of the 0x12 wrestlers whose two checksums hold into rows 0x54 to 0x65 (unpackCostume,
 * unpackWrestler). Returns 0 or the libultra error.
 */
s32 func_800E5744_ovl1(s32 arg0) {
    RecA *p = D_80104BD0->unk0;
    RecB *q = D_80104BD0->unk1368;
    s32 i;
    s32 j;
    s32 n;
    s32 sum;

    func_800E4BA4_ovl1();
    D_80104BC8 = func_800E4E6C_ovl1(arg0);
    if (D_80104BC8 == 0) {
        D_80104BC8 = func_800E56DC_ovl1();
        if (D_80104BC8 == 0) {
            sum = func_800E4AF0_ovl1(D_80104BD0, 0x22E0);
            if (func_800E4B78_ovl1(D_80104BD0->sum) == sum) {
                for (i = 0; i < 0x12; i++, p++, q++) {
                    sum = func_800E4AF0_ovl1(p, 0x110);
                    if (func_800E4B78_ovl1(p->sum) != sum) {
                        continue;
                    }
                    sum = func_800E4AF0_ovl1(q, 0xD8);
                    if (func_800E4B78_ovl1(q->sum) != sum) {
                        continue;
                    }
                    n = i + 0x54;
                    for (j = 0; j < 4; j++) {
                        func_800E28C8_ovl1(D_80104BD0->unk0[i].a[j], func_8000B4B8(n, j));
                    }
                    func_800E2A7C_ovl1(&D_80104BD0->unk1368[i], func_8000B560(n));
                }
            }
        }
    }
    func_800E4BC8_ovl1();
    return D_80104BC8;
}

#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Game;

extern Game D_800A9478;

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[1];
} S800A84F0;

extern S800A84F0 D_800A84F0;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[8];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Work;

extern Work D_800A10E4;

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u8 pad62[0x26];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
    u8 pad18[0x120];
} Menu;

extern Menu D_80158360[];
extern s32 D_80158344;

s32 func_8010FBE4_ovl3(s16 (*)[2], s32);
s32 func_8010F558_ovl3(s32);
s32 func_801300F8_ovl3(s32);
void func_80130E98_ovl3(s32);
void func_80109FF4_ovl3(Res *, s32);
void func_8010FD48_ovl3(s16 (*)[2]);

/* func_8010FE8C_ovl3 - name: stepPairResult(record)
 *
 * One step of entering the two sides' numbers of a result record (record +6 and +7, the chosen side first,
 * func_8010FBE4_ovl3): while the entry is open (D_800A10E4 + 0x24 = 2) it waits for func_8010F558_ovl3 and then stores
 * them, into the row that func_801300F8_ovl3 names or into D_800A9478 + 0x116 and + 0x118 (and returns the first);
 * otherwise it opens the entry. Returns -1 when nothing was stored.
 */
s32 func_8010FE8C_ovl3(Res *arg0) {
    s16 pos[3][2];
    s32 r;
    s32 side;
    s32 a;
    s32 b;
    s32 n;

    side = func_8010FBE4_ovl3(pos, D_80158344);
    n = side ? 1 : 2; /* never read; a guess: a dead test here is what keeps r = -1 after the call */
    r = -1;
    if (side != 0) {
        a = arg0->unk6;
        b = arg0->unk7;
    } else {
        a = arg0->unk7;
        b = arg0->unk6;
    }
    D_800A9478.unk116 = -1;
    D_800A9478.unk118 = -1;
    { /* inner block: gives p its register after &D_800A9478.unk116 (s5, s4) */
        Part *p = D_80158360[10].unk14;
        Part *q = &p[1];

        if (D_800A10E4.unk24 == 2) {
            if (func_8010F558_ovl3(0) != 0) {
                n = func_801300F8_ovl3(D_800A10E4.unk30);
                if (n != 0) {
                    if (n & 0x80) {
                        D_800A84F0.unk8[n & 0xF].unk7 = a;
                    } else {
                        D_800A84F0.unk8[n & 0xF].unk6 = a;
                    }
                    func_80130E98_ovl3(2);
                } else {
                    D_800A9478.unk116 = a;
                    D_800A9478.unk118 = b;
                    D_800A10E4.unk30 = D_800A9478.unk112 - 1;
                    D_800A84F0.unk8[D_800A10E4.unk30].unk6 = a;
                    D_800A84F0.unk8[D_800A10E4.unk30].unk7 = b;
                    r = a;
                }
                D_800A10E4.unk24 = 1;
            }
        } else {
            if (D_80158344 == 3 || D_80158344 == 4) {
                n = 0;
            } else {
                n = D_80158344;
            }
            func_80109FF4_ovl3(&D_800A84F0.unk8[D_800A10E4.unk30], n);
            if (n != 0) {
                D_800A10E4.unk28 = 1;
                D_800A10E4.unk2C = 8;
                D_800A10E4.unk24 = 2;
                p[1].unk60 = a | 0x1300;
                if (a >= D_800A10E4.unk18) {
                    p[1].unk60 = a | 0x1380;
                }
            }
        }
        if (D_800A10E4.unk28 != 0) {
            q->unk56 = 0xFF;
            q->unk4A &= 0xFFF0;
            func_8010FD48_ovl3(pos);
        } else {
            q->unk4A |= 1;
        }
    }
    return r;
}

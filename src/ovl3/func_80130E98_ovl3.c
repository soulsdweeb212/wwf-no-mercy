#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    s16 unk50;
    u8 pad52[0x56 - 0x52];
    u8 unk56;
    u8 pad57[0x5A - 0x57];
    u16 unk5A;
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0x88 - 0x7C];
} Part;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x112 - 0x108];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x128 - 0x11A];
    Slot unk128[0x32];
} Unk800A9478;

extern Unk800A9478 D_800A9478;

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
    Res unk8[0x46];
} Unk800A84F0;

extern Unk800A84F0 D_800A84F0;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    void *unk34;
} Unk800A10E4;

extern Unk800A10E4 D_800A10E4;

extern Part *D_80158FA4;
s32 func_80130124_ovl3(s32);

/* func_80130E98_ovl3 - name: stepPairing(dir)
 *
 * Moves D_800A10E4 +0x30 to the previous (dir < 0) or next pairing of D_800A84F0 whose two slots are both set,
 * wrapping round at +0x112 - 2; dir 2 starts from the first and also skips pairings whose +2 is set, and copies the
 * pairing's slots to +0x116 and +0x118. Returns -1 when both slots are on the first side (below D_800A10E4 +0x18),
 * 1 when both are on the second, else 0 (and 0 at once for dir 0).
 */
s32 func_80130E98_ovl3(s32 arg0) {
    s32 n;

    if (arg0 == 0) {
        return 0;
    }
    if (arg0 == 2) {
        D_800A10E4.unk30 = -1;
    }
    n = D_800A10E4.unk30;
    do {
        do {
            if (arg0 < 0) {
                n--;
                if (n < 0) {
                    n = D_800A9478.unk112 - 2;
                }
            } else {
                n++;
                if (n > D_800A9478.unk112 - 2) {
                    n = 0;
                }
            }
        } while (n != D_800A10E4.unk30
                 && (D_800A84F0.unk8[n].unk6 < 0 || D_800A84F0.unk8[n].unk7 < 0));
    } while (arg0 == 2 && n != D_800A10E4.unk30 && D_800A84F0.unk8[n].unk2 != 0);
    D_800A10E4.unk30 = n;
    if (arg0 == 2) {
        D_800A9478.unk116 = D_800A84F0.unk8[n].unk6;
        D_800A9478.unk118 = D_800A84F0.unk8[n].unk7;
        D_80158FA4->unk4C = func_80130124_ovl3(n);
    }
    if (D_800A84F0.unk8[n].unk6 < D_800A10E4.unk18 && D_800A84F0.unk8[n].unk7 < D_800A10E4.unk18) {
        return -1;
    }
    if (D_800A84F0.unk8[n].unk6 >= D_800A10E4.unk18 && D_800A84F0.unk8[n].unk7 >= D_800A10E4.unk18) {
        return 1;
    }
    return 0;
}

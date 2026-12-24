#include "common.h"

typedef struct {
    u8 pad0[0x114];
} E80097FE0;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

s32 func_80036110(void);
s32 func_8000AD94(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 and func_800D9AB0_ovl1 */
s32 func_8000AE38(s32);
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif
s32 func_80136934_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000BAD8 */
void func_8000BAD8(s32, s32, E80097FE0 *);
#endif
extern E80097FE0 D_80097FE0[];
extern S800A5FB8 D_800A5FB8;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s32 D_800A9950;

/* func_8013697C_ovl3 - name: choosePartners()
 *
 * Chooses the partners (entrants 2 and 3) of the two wrestlers (its own comment): each wrestler's own partner
 * (wrestlerMoveValue 0x22 and 0x26) when he is open and allowed (func_80136934_ovl3); with D_800A9950 bit 0x200 a
 * random one otherwise. Builds each partner's record (func_8000BAD8).
 */
void func_8013697C_ovl3(void) {
    s32 i;
    s32 id;
    s32 kind;
    s32 k;
    s32 mask;
    s32 n;

    D_800BD4D0[2] = 0;
    D_800A9358[2] = 0;
    D_800BD4D0[3] = 0;
    D_800A9358[3] = 0;
    for (i = 0; i < 2; i++) {
        id = func_8000AD94(D_800A4038[i], 0x22);
        kind = func_8000AD94(D_800A4038[i], 0x26);
        if (id != 0 && func_800D9AB0_ovl1(0, id, 0) != 0 && func_80136934_ovl3(id) != 0) {
            D_800BD4D0[i + 2] = D_800A4038[i + 2] = id;
            D_800A9358[i + 2] = D_800A8958[i + 2] = kind;
            D_800A5FB8.unk70[i + 2] = 0;
#ifdef TARGET_PC
            /* PC: func_8000BAD8 takes the record of 0x114 bytes as bytes (port_decls.h). */
            func_8000BAD8(D_800BD4D0[i + 2], D_800A9358[i + 2], D_80097FE0[i + 2].pad0);
#else
            func_8000BAD8(D_800BD4D0[i + 2], D_800A9358[i + 2], &D_80097FE0[i + 2]);
#endif
        }
    }
    if (D_800A9950 & 0x200) {
        for (i = 0; i < 2; i++) {
            if (D_800BD4D0[i + 2] == 0) {
                mask = 0;
                do {
                    n = func_80036110() % 100;
                    if (n < 50 && !(mask & 1)) {
                        k = 0;
                        mask |= 1;
                    } else if (n < 80 && !(mask & 2)) {
                        k = 1;
                        mask |= 2;
                    } else if (n < 100 && !(mask & 4)) {
                        k = 2;
                        mask |= 4;
                    } else {
                        k = 3;
                    }
                    if (k == 3) {
                        kind = 0;
                        id = func_8000AE38(func_80036110() % 65);
                    } else {
                        id = func_8000AD94(D_800A4038[i ^ 1], k + 0x1F);
                        kind = func_8000AD94(D_800A4038[i ^ 1], k + 0x23);
                    }
                } while (id == 0 || func_800D9AB0_ovl1(0, id, 0) == 0 || func_80136934_ovl3(id) == 0);
                D_800A4038[i + 2] = D_800BD4D0[i + 2] = id;
                D_800A8958[i + 2] = D_800A9358[i + 2] = kind;
                D_800A5FB8.unk70[i + 2] = 0;
#ifdef TARGET_PC
                /* PC: as above */
                func_8000BAD8(D_800BD4D0[i + 2], D_800A9358[i + 2], D_80097FE0[i + 2].pad0);
#else
                func_8000BAD8(D_800BD4D0[i + 2], D_800A9358[i + 2], &D_80097FE0[i + 2]);
#endif
            }
        }
    }
}

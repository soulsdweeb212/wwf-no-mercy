#include "common.h"

typedef struct {
    u8 b[0x18];
    s32 unk18;
} Rec;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

typedef struct {
    s32 unk0;
    u8 unk4[4];
} S8009ED20;

void bzero(void *, s32);
s32 func_80036110(void);
#ifdef TARGET_PC
/* PC: D_800A10EC is the s32 at +8 of D_800A10E4 (a name inside another object). */
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#else
extern s32 D_800A10EC; /* D_800A10E4 + 8 */
#endif
extern Rec D_800A3DC0[4]; /* D_800A1974 + 0x244C */
extern S800A5FB8 D_800A5FB8;
extern S8009ED20 D_8009ED20;
extern s32 D_800457AC;

/* makes up the result of a match that was not played; j, k start uninitialised, as in the ROM */
void func_80137E40_ovl3(void) {
    s32 man[4] = { 0, 1, 2, 3 };
    s32 team[4] = { 0, 0, 0, 0 };
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 t;
    u8 *p;

    bzero(D_800A3DC0, sizeof(D_800A3DC0));
    for (i = 0; i < 4; i++) {
        if (D_800A5FB8.unk70[i] == 0) {
            team[i] = 1;
        }
    }
    for (i = 4; i < D_800457AC + 3; i++) {
        j += func_80036110() % 4;
        j &= 3;
        while (man[j] >= D_800457AC) {
            j += func_80036110() % 4;
            j &= 3;
        }
        do {
            k += func_80036110() % 4;
            k &= 3;
        } while (k == j);
        if (team[k] != 0) {
            p = &D_800A3DC0[k].b[8];
        } else {
            p = &D_800A3DC0[k].b[4];
        }
        p[j]++;
        if (team[k] != 0) {
            D_800A3DC0[k].b[1] = 1;
            D_800A3DC0[k].b[2]++;
            p = &D_800A3DC0[k].b[0x10];
            if (man[k] >= D_800457AC) {
                D_800A3DC0[k].b[0x15]++;
            } else {
                p[func_80036110() % 4]++;
            }
        } else {
            D_800A3DC0[k].b[0] = 1;
            D_800A3DC0[k].b[0x16]++;
            p = &D_800A3DC0[k].b[0xC];
            if (man[k] >= D_800457AC) {
                D_800A3DC0[k].b[0x14]++;
            } else {
                p[func_80036110() % 4]++;
            }
        }
        if (team[j] != 0) {
            D_800A3DC0[j].b[1] = 1;
            D_800A3DC0[j].b[3]++;
        } else {
            D_800A3DC0[j].b[0] = 1;
            D_800A3DC0[j].b[0x17]++;
        }
        t = func_80036110();
        t &= 3;
        if (t == 0) {
            team[j] ^= 1;
        }
        man[j] = i;
    }
    if (D_8009ED20.unk4[0] != 0) {
        for (i = 0, n = 0; i < 4; i++) {
            n += D_8009ED20.unk4[i];
            D_800A3DC0[i].unk18 = n - 1;
        }
    } else {
        for (i = 0; i < 4; i++) {
            t = i - 4;
            D_800A3DC0[i].unk18 = D_800457AC + t;
        }
    }
    for (i = 0; i < 4; i++) {
        if (man[i] < D_800457AC) {
            switch (i) {
            case 0:
                D_800A10EC = 1;
                break;
            case 1:
                D_800A10EC = 2;
                break;
            case 2:
                D_800A10EC = 4;
                break;
            default:
                D_800A10EC = 8;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        /* empty in the ROM too */
    }
}

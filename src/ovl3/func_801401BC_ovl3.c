#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x1A];
} Rec; /* 0x1C */

typedef struct {
    u8 pad0[0x244C];
    Rec unk244C[4];
} S800A1974;

#ifdef TARGET_PC
/* PC: the four rows at +0x244C of D_800A1974 are D_800A3DC0 (port_decls.h's EntrantRow), a variable of its own;
 * D_800A1974 itself is a place inside D_800A1130 (+0x844), whose whole 0x2C90 bytes overlay 4 uses. */
extern EntrantRow D_800A3DC0[4];
#else
extern S800A1974 D_800A1974;
#endif
extern s32 D_8015B930[4][11];
extern u16 D_80156B80[4][25];

/* one step of the result table: copies the values of the four wrestlers */
void func_801401BC_ovl3(s32 arg0) {
    s32 d = -1;
    s32 c = -1;
    s32 b = -1;
    s32 a = -1;
    s32 i;

    switch (arg0) {
    case 0:
        a = 0;
        b = 4;
        break;
    case 1:
        a = 1;
        b = 5;
        break;
    case 2:
        a = 2;
        b = 6;
        break;
    case 3:
        a = 3;
        b = 7;
        break;
    case 4:
        a = 8;
        b = 10;
        break;
    case 5:
        a = 9;
        b = 11;
        break;
    case 6:
        a = 12;
        b = 16;
        break;
    case 7:
        a = 13;
        b = 17;
        break;
    case 8:
        a = 14;
        b = 18;
        break;
    case 9:
        a = 15;
        b = 19;
        c = 20;
        d = 21;
        break;
    }
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        /* PC: D_800A3DC0 (see above) */
        if (D_800A3DC0[i].unk0 != 0) {
#else
        if (D_800A1974.unk244C[i].unk0 != 0) {
#endif
            D_8015B930[i][arg0] = D_80156B80[i][a];
            if (c >= 0) {
                D_8015B930[i][arg0] |= (D_80156B80[i][c] & 0x3F) << 12;
            }
#ifdef TARGET_PC
            /* PC: D_800A3DC0 (see above) */
            if (D_800A3DC0[i].unk1 != 0) {
#else
            if (D_800A1974.unk244C[i].unk1 != 0) {
#endif
                D_8015B930[i][arg0] |= ((D_80156B80[i][b] & 0x3F) << 6) | 0x1000000;
                if (d >= 0) {
                    D_8015B930[i][arg0] |= (D_80156B80[i][d] & 0x3F) << 18;
                }
            }
        } else {
            D_8015B930[i][arg0] = D_80156B80[i][b];
            if (d >= 0) {
                D_8015B930[i][arg0] |= (D_80156B80[i][d] & 0x3F) << 12;
            }
        }
        if (arg0 == i) {
            D_8015B930[i][i] = -1;
        }
        if (arg0 + 1 == 10) {
            D_8015B930[i][10] = D_80156B80[i][22] - D_80156B80[i][23] + D_80156B80[i][24];
        }
    }
}

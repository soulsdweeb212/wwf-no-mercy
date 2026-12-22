#include "common.h"

typedef struct {
    u8 b[0x1C];
} Rec;

typedef struct {
    u8 pad0[0x244C];
    Rec unk244C[4];
} S800A1974;

typedef struct {
    u16 v[25];
} Row;

#ifdef TARGET_PC
/* PC: the four rows at +0x244C of D_800A1974 (0x244C bytes) are D_800A3DC0, a variable of its own. */
extern Rec D_800A3DC0[4];
#else
extern S800A1974 D_800A1974;
#endif
extern s32 D_8015B930[4][11];
extern Row D_80156B80[4];
s32 func_8010AED8_ovl3(s32);

/* fills the result table's rows from the four wrestlers' counters */
void func_80138D10_ovl3(void) {
    s32 i;
    s32 j;
    Row *p;
    Rec *q;

    for (i = 0; i < 4; i++) {
        for (j = 24; j >= 0; j--) {
            D_80156B80[i].v[j] = 0;
        }
    }
    p = D_80156B80;
#ifdef TARGET_PC
    /* PC: the rows are D_800A3DC0 (see above). */
    q = D_800A3DC0;
#else
    q = D_800A1974.unk244C;
#endif
    for (i = 0; i < 4; i++) {
        p[i].v[0] = q[i].b[4];
        p[i].v[1] = q[i].b[5];
        p[i].v[2] = q[i].b[6];
        p[i].v[3] = q[i].b[7];
        p[i].v[4] = q[i].b[8];
        p[i].v[5] = q[i].b[9];
        p[i].v[6] = q[i].b[10];
        p[i].v[7] = q[i].b[11];
        p[i].v[8] = q[i].b[22];
        p[i].v[9] = q[i].b[23];
        p[i].v[10] = q[i].b[2];
        p[i].v[11] = q[i].b[3];
        p[i].v[12] = q[i].b[12];
        p[i].v[13] = q[i].b[13];
        p[i].v[14] = q[i].b[14];
        p[i].v[15] = q[i].b[15];
        p[i].v[16] = q[i].b[16];
        p[i].v[17] = q[i].b[17];
        p[i].v[18] = q[i].b[18];
        p[i].v[19] = q[i].b[19];
        p[i].v[20] = q[i].b[20];
        p[i].v[21] = q[i].b[21];
    }
    for (i = 0; i < 4; i++) {
        p = &D_80156B80[i];
        p->v[22] = p->v[12] * 2000 + p->v[13] * 1000 + p->v[14] * 500 + p->v[15] * 100;
        p->v[23] = p->v[9] * 100;
        if (func_8010AED8_ovl3(i) == 1) {
            p->v[24] = 3000;
        }
#ifdef TARGET_PC
        /* PC: as above. */
        if (D_800A3DC0[i].b[0] && D_800A3DC0[i].b[1]) {
#else
        if (D_800A1974.unk244C[i].b[0] && D_800A1974.unk244C[i].b[1]) {
#endif
            D_8015B930[i][0] = D_8015B930[i][1] = D_8015B930[i][2] = D_8015B930[i][3] = D_8015B930[i][4] =
                D_8015B930[i][5] = D_8015B930[i][6] = D_8015B930[i][7] = D_8015B930[i][8] = D_8015B930[i][9] =
                    0x01000000;
        }
        D_8015B930[i][i] = -1;
    }
}

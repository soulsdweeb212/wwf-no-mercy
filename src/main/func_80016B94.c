#include "common.h"

typedef struct { u8 x[16]; } A;
typedef struct { u8 x[20]; } B;
typedef struct { u8 x[36]; } C;
extern s32 D_800484EC;
#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays, whose records are larger than on the N64 */
extern A D_80076A60[2][11];
extern A D_80076920[2][2][5];
extern B D_800767E0[4][4];
extern C D_800765A0[4][4];
extern u8 D_80076578[];
#endif
void func_8000D610(void *);
void func_8000DD30(void *);
void func_8000DE40(void *);
void func_80010938(void *);
void func_80016B94(void) {
    u32 i, j, k;
    if (D_800484EC != 0) {
        D_800484EC = 0;
        for (i = 0; i < 2; i++)
            for (j = 0; j < 11; j++)
                func_8000D610(&D_80076A60[i][j]);
        for (i = 0; i < 2; i++)
            for (j = 0; j < 2; j++)
                for (k = 0; k < 5; k++)
                    func_8000D610(&D_80076920[i][j][k]);
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                func_8000DD30(&D_800767E0[i][j]);
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                func_8000DE40(&D_800765A0[i][j]);
        func_80010938(D_80076578);
    }
}

#include "common.h"

typedef struct { char pad[0xDC]; } A;
typedef struct { char pad[0x7C]; } B;
extern A D_80091CC0[][28];
extern B D_800A1130[][23];
extern float D_800A1164[], D_800A1178[], D_800A1180[], D_800A1190[], D_800A1194[], D_800A1198[];
void func_80011554(void *, void *, void *, void *);
void func_80011FB8(s16 arg0) {
    u32 i;
    int off;
    for (i = 1; i < 0x17U; i++) {
        if ((u32)(i - 0x14) >= 2U) {
            A *q = &D_80091CC0[arg0][i];
            char *p = (char *)&D_800A1130[arg0][i];
            off = arg0 * 0xB24 + i * 0x7C;
            func_80011554(q, p + 0x48, p + 0x30, p + 0x3C);
            *(float *)((char *)D_800A1190 + off) = *(float *)((char *)D_800A1178 + off);
            *(float *)((char *)D_800A1194 + off) = *(float *)((char *)D_800A1164 + off);
            *(float *)((char *)D_800A1198 + off) = *(float *)((char *)D_800A1180 + off);
        }
    }
}

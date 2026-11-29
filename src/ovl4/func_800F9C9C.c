#include "common.h"

typedef struct { s32 b; char p2[0x86]; s16 c; s16 d; char p3[0x358 - 0x8E]; } E;
typedef struct { char p0[8]; s32 a; char p1[0x92]; s16 c; } F;
extern F *D_80159618;
extern F *D_8016B8E8;
extern char *D_8016B8EC;

s32 func_800F9C9C(void) {
    s32 i;
    E *e = (E *)(D_8016B8EC + 0x14);
    for (i = 0; i < 4; i++) {
        if (e[i].d != -1 &&
            D_8016B8E8->c != e[i].c &&
            D_80159618->c != e[i].c &&
            D_8016B8E8->a == ((s32 *)&e[i])[-3]) {
            switch (e[i].b) {
            case 10:
            case 0x61:
            case 0x62:
            case 0x71:
            case 0x72:
            case 0x73:
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
            case 0x79:
            case 0x7A:
            case 0x7B:
                return 1;
            }
        }
    }
    return 0;
}

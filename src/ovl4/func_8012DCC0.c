#include "common.h"

extern char D_80147218[];
extern char D_801475A0[];
extern char D_80147660[];
extern char D_801476C0[];
extern char D_80147780[];
extern char D_8014B530[];
extern char D_8014C2B8[];
extern void *D_80147214;
extern void *D_8014762C;
extern void *D_8014765C;
extern void *D_8014774C;
extern void *D_8014777C;
extern void *D_80147C40;
extern void *D_8014B5D8;
extern void *D_8014B5DC;
extern void *D_8014B61C;
extern void *D_8014C39C;
extern void *D_8014C3A0;
extern void *D_8014C3A4;
extern void *D_8014C3A8;
extern void *D_8014C3AC;
extern void *D_8014C3B0;
extern void *D_8014CACC;
extern void *D_8014CB94;
extern void *D_8014CBD0;

void func_8012DCC0(s32 arg0) {
    switch (arg0) {
    case 0:
        D_8014762C = D_801475A0;
        D_8014765C = D_80147660;
        break;
    case 1:
        D_8014774C = D_801476C0;
        D_8014777C = D_80147780;
        D_80147C40 = D_80147780;
        break;
    case 2:
        D_80147214 = D_80147218;
        D_8014CACC = NULL;
        break;
    case 3:
        D_8014B5D8 = D_8014B530;
        D_8014B5DC = D_8014B530;
        D_8014CB94 = NULL;
        D_8014B61C = NULL;
        break;
    case 4:
        D_8014C39C = D_8014C2B8;
        D_8014C3A0 = D_8014C2B8;
        D_8014CBD0 = NULL;
        break;
    case 5:
        D_8014C3A4 = D_8014C2B8;
        D_8014C3A8 = D_8014C2B8;
        break;
    case 6:
        D_8014C3AC = D_8014C2B8;
        D_8014C3B0 = D_8014C2B8;
        break;
    }
}

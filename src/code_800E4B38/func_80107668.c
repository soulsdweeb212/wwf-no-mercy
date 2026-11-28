#include "common.h"

typedef struct { char p0[0xC]; s16 h0C; char pe[0x32]; s16 h40; s16 h42; } G;
typedef struct { char p0[0x9E]; s16 h9E; } H;
extern G *D_8015A6F0;
extern H *D_8016B8E8;
extern f64 D_80150400, D_80150408, D_80150410, D_80150418;
extern f32 D_80159674, D_8015967C;
extern void func_800FCEB4();

void func_80107668(void) {
    s16 s;
    if (D_8016B8E8->h9E == 2) {
        switch (D_8015A6F0->h42) {
        case 0:
            if ((f64)D_80159674 < D_80150400) s = 0x400; else s = 0x200;
            break;
        case 1:
            if ((f64)D_8015967C < D_80150408) s = 0x200; else s = 0x400;
            break;
        case 2:
            s = 0x200;
            if (D_8015A6F0->h40 != 2) break;
            goto call;
        case 3:
            s = 0x400;
            if (D_8015A6F0->h40 != 2) goto store;
            goto call;
        default:
            goto bad;
        }
    } else {
        switch (D_8015A6F0->h42) {
        case 0:
            s = 0x100;
            if (D_8015A6F0->h40 != 0) break;
            goto call;
        case 1:
            s = 0x800;
            if (D_8015A6F0->h40 != 0) break;
        call:
            func_800FCEB4(0);
            break;
        case 2:
            if (D_80150410 < (f64)D_80159674) s = 0x800; else s = 0x100;
            break;
        case 3:
            if (D_80150418 < (f64)D_8015967C) s = 0x100; else s = 0x800;
            break;
        default:
        bad:
            func_800FCEB4(0);
            return;
        }
    }
store:
    D_8015A6F0->h0C = s;
}

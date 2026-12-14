#include "common.h"

typedef struct { char p0[0xC]; s16 h0C; char pe[0x32]; s16 h40; s16 h42; } G;
typedef struct { char p0[0x9E]; s16 h9E; } H;
extern G *D_8015A6F0;
extern H *D_8016B8E8;
extern f64 D_80150400, D_80150408, D_80150410, D_80150418;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_80159674, D_8015967C;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif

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
            if (D_8015A6F0->h40 == 2) func_800FCEB4(0);
            break;
        case 3:
            s = 0x400;
            if (D_8015A6F0->h40 == 2) func_800FCEB4(0);
            break;
        default:
            func_800FCEB4(0);
            return;
        }
    } else {
        switch (D_8015A6F0->h42) {
        case 0:
            s = 0x100;
            if (D_8015A6F0->h40 == 0) func_800FCEB4(0);
            break;
        case 1:
            s = 0x800;
            if (D_8015A6F0->h40 == 0) func_800FCEB4(0);
            break;
        case 2:
            if (D_80150410 < (f64)D_80159674) s = 0x800; else s = 0x100;
            break;
        case 3:
            if (D_80150418 < (f64)D_8015967C) s = 0x100; else s = 0x800;
            break;
        default:
            func_800FCEB4(0);
            return;
        }
    }
    D_8015A6F0->h0C = s;
}

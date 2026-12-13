#include "common.h"

typedef struct { char p0[0x48]; s32 f48; char p4c[4]; s16 f50; char p52[0x16]; f32 f68; char p6c[0x16]; u16 f82; } A6F0;
typedef struct { char p[0x9E]; s16 f9E; char pa0[0x4E]; u8 fEE; } B8E8;
extern s32 func_800FA26C();
extern void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
extern s32 func_8012E040(s16);
#endif
extern void func_800F9FB4(void *);
extern s32 D_80097EC0;
extern s16 D_8014585C[];
extern f64 D_8014F2E8;
extern A6F0 *D_8015A6F0;
extern s8 D_8016B718[];
extern B8E8 *D_8016B8E8;
extern s8 D_8016B9CE;

void func_800F9E40(void) {
    u8 t;
    if (!(D_8015A6F0->f82 & 1) || D_8016B718[D_8016B8E8->f9E] == 0 || func_800FA26C() == 0) {
        t = D_8016B8E8->fEE;
        if (t & 2) {
            func_800FCEB4(0x32);
            return;
        }
        if (!(t & 4) && D_8015A6F0->f50 > 0x50 && func_8012E040(D_8014585C[D_8016B9CE]) != 0) {
            if ((D_80097EC0 & 0x1000) && (D_8015A6F0->f82 & 1) && func_8012E040(0x32) != 0) {
                func_800FCEB4(0x71);
                return;
            }
            func_800FCEB4(0x31);
            return;
        }
        if (D_8015A6F0->f48 == 0x13 && D_8014F2E8 < D_8015A6F0->f68) {
            func_800FCEB4(0x30);
            return;
        }
        func_800F9FB4(D_8015A6F0);
    }
}

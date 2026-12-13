#include "common.h"

typedef struct { char p0[0xC]; u16 f0C; char p0e[0x30]; s16 f3E; char p40[8]; s32 f48; char p4c[0x14]; f32 f60; char p64[0x2C]; f32 f90; } A;
typedef struct { char p0[0x14]; s32 f14; char p18[0x68]; u16 f80; } B;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FBE54 */
s32 func_800FBE54(s32);
#endif
void func_800FCEB4(s32);
s32 func_8012E040(s32);
extern s16 D_801459A0[];
extern f32 D_801459AC[];
extern f64 D_8014F798;
extern f64 D_8014F7A0;
extern f64 D_8014F7A8;
extern f64 D_8014F7B0;
extern B *D_80159618;
extern s8 D_80159980;
extern A *D_8015A6F0;
#ifdef TARGET_PC /* on PC, the pointer that it is */
extern struct ObjE_800FBE54 *D_8016B8E8;
#else
extern s32 D_8016B8E8;
#endif
extern s8 D_8016B93C;

void func_800FBA08(void) {
    s32 v;
    if (func_800FBE54(D_8016B8E8) != 0) {
        func_800FCEB4(0x81);
    } else if (func_8012E040(*(s32 *)((char *)D_8015A6F0 + 0x20)) == 0) {
        func_800FCEB4(0x7C);
    } else if (!(D_8015A6F0->f60 < D_8014F798)) {
        func_800FCEB4(0x7C);
    } else {
        if (D_8015A6F0->f90 < D_8014F7A0 && D_8015A6F0->f60 < D_8014F7A8 &&
            ((v = D_8015A6F0->f48) > 0x14 || v < 0xF) &&
            !(D_80159618->f80 & 5)) {
            if (func_8012E040((s16)(D_801459A0[D_8016B93C] * D_801459AC[D_80159980])) != 0) {
                func_800FCEB4(0x84);
                return;
            }
        }
        if (D_8015A6F0->f60 < D_8014F7B0 && D_80159618->f14 == 0xC8 && D_8015A6F0->f3E < 10 &&
            func_8012E040(*(s32 *)((char *)D_8015A6F0 + 0x20)) != 0) {
            D_8015A6F0->f0C = 0x8000;
        } else {
            func_800FCEB4(0x7C);
        }
    }
}

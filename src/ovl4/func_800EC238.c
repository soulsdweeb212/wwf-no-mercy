#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_8009FDEC[];
extern u8 D_800A5FB8[];
extern u8 D_8016AE14[];
extern u8 D_80090B90[];
extern u8 D_8009FF78[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern s32 func_800EB6D4(void *, s32);
#endif
extern s32 func_8012E040(s32);

void func_800EC940(s32 arg0);

void func_800EC880(void *arg0, s32 arg1);

s32 func_800EC7D8(void *arg0, void *arg1, s32 arg2);

void func_800EC238(void *arg0, void *arg1) {
    u16 t;
    if (F(arg0, u16, 0x82) & F(arg1, u16, 0x82) & 0x3C5) {
        t = F(arg1, u16, 0x80);
        if (!(t & 1)) {
            if (t & 8) {
                if (!(t & 0x10)) {
                    if (func_8012E040(0x12C)) {
                        func_800EB6D4(arg1, 0x31);
                        F(arg1, s32, 0x18) = 4;
                    }
                }
            }
        }
    }
}

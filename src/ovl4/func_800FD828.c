#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4(s32);
#endif
extern f64 D_8014FC38;
extern f64 D_8014FC40;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern struct { char p[0x42]; s16 f42; char q[0x68 - 0x44]; f32 f68; } *D_8015A6F0;
extern struct { char p[8]; s32 f8; s32 fc; s32 f10; s32 f14; char q[0x82 - 0x18]; u16 f82; char r[0x9E - 0x84]; s16 f9e; char s[0xE9 - 0xA0]; u8 fe9; } *D_8016B8E8;

void func_800FD828(void) {
    if (D_8016B8E8->f14 == 1) {
        if (D_8016B8E8->fe9 & 1) {
            if (D_8016B8E8->f8 != D_8016B8E8->fc && D_8014FC38 < D_8015A6F0->f68) {
                D_8016B8E8->f8 = D_8016B8E8->fc;
                return;
            }
        }
        if (D_8016B8E8->f82 & 4) {
            if (D_8014FC40 <= D_8015967C) {
                func_800FCEB4(0x47);
            } else if (D_8016B8E8->f9e == 2) {
                if (D_8015A6F0->f42 < 2) {
                    func_800FCEB4(0x48);
                }
            } else {
                if (D_8015A6F0->f42 >= 2) {
                    func_800FCEB4(0x48);
                }
            }
        }
    }
}

#include "common.h"

typedef struct Man {
    char pad0[0xE7];
    s8 unkE7;
    char padE8[7];
    u8 unkEF;
    char padF0[0x1C];
    s32 unk10C;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013061C and func_80142E24 */
s32 func_8013061C(Man *);
s32 func_80142E24(Man *);
#endif
f32 func_8011CC80(Man *, s32);
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);

s32 func_80130690(Man *man, s32 arg1, s32 angle) {
    s32 anim;
    s32 diff;
    s32 n;

#ifdef TARGET_PC /* on PC, 0 for the a1 that the N64 leaves unset: no result of func_8013061C depends on it */
    anim = func_8013061C((u8 *)man, 0);
#else
    anim = func_8013061C(man);
#endif
    if (man->unkEF & 1) {
        anim = func_80142E24(man) * 7 + 0x306D;
    } else if (func_8011CC80(man, man->unkE7) < 15.0) {
        anim = man->unkE7 * 6 + 0x2E15;
    } else {
        anim = anim * 6 + 0x2DE8;
    }
    diff = func_8012E294(man->unk10C, angle);
    if (func_8012E0DC(diff) < 0x155) {
        n = 0;
    } else if (func_8012E0DC(diff) >= 0x6AB) {
        n = 3;
    } else if (diff < 0) {
        if (func_8012E0DC(diff) < 0x38E) {
            n = 1;
        } else {
            n = 2;
        }
    } else {
        n = (func_8012E0DC(diff) < 0x38E) ? 5 : 4;
    }
    return anim + n;
}

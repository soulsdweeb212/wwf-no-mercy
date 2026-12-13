#include "common.h"

typedef struct Man {
    char pad0[0xE7];
    s8 unkE7;
    char padE8[7];
    u8 unkEF;
} Man;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013061C and func_80142E24 */
s32 func_8013061C(Man *);
s32 func_80142E24(Man *);
#endif
f32 func_8011CC80(Man *, s32);

s32 func_801307B8(Man *man, s32 arg1, s32 kind) {
    s32 anim;
    s32 n;

#ifdef TARGET_PC /* on PC, 0 for the a1 that the N64 leaves unset: no result of func_8013061C depends on it */
    n = func_8013061C((u8 *)man, 0);
#else
    n = func_8013061C(man);
#endif
    switch (kind) {
    case 1:
        if (man->unkEF & 1) {
            anim = func_80142E24(man) * 7 + 0x306C;
        } else if (func_8011CC80(man, man->unkE7) < 15.0) {
            anim = man->unkE7 + 0x2DE2;
        } else {
            anim = n + 0x2DD9;
        }
        break;
    case 7:
        anim = n + 0x2DD9;
        break;
    }
    return anim;
}

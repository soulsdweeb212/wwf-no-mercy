#include "common.h"

typedef struct { char p[0x18]; u8 f18; char q[0xC3]; } A;
typedef struct { u8 f; char q[0xDB]; } A2;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80052354 */
extern int D_80052354[];
#endif
extern u16 D_80052518[], D_800525B0[], D_80052738[], D_800527CC[];
extern u8 D_8007D7C8[], D_8007E880[], D_800836F0[], D_80083B90[];
extern A D_8007EC60[], D_80082D40[];
extern A2 D_8007EC78[], D_80082D58[];
extern s16 D_80083FDE;

void func_8002173C(s16 arg) {
    u32 i;
    A *e;
    if (arg != 0) {
        D_8007D7C8[0] &= 0x7F;
        if (D_80052354[D_80083FDE] != 0) D_8007E880[0] &= 0x7F;
        if (D_80052738[D_80083FDE] != 0) D_800836F0[0] &= 0x7F;
        if (D_800527CC[D_80083FDE] != 0) D_80083B90[0] &= 0x7F;
        e = D_8007EC60;
        for (i = 0; i < D_80052518[D_80083FDE]; i++, e++) {
            e->f18 &= 0x7F;
        }
        e = D_80082D40;
        for (i = 0; i < D_800525B0[D_80083FDE]; i++, e++) {
            e->f18 &= 0x7F;
        }
    } else {
        D_8007D7C8[0] |= 0x80;
        D_8007E880[0] |= 0x80;
        D_800836F0[0] |= 0x80;
        D_80083B90[0] |= 0x80;
        for (i = 0; i < 0x3D; i++) {
            D_8007EC78[i].f |= 0x80;
        }
        for (i = 0; i < 9; i++) {
            D_80082D58[i].f |= 0x80;
        }
    }
}

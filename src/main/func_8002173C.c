#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode A;
#define f18 unk18
#else
typedef struct { char p[0x18]; u8 f18; char q[0xC3]; } A;
typedef struct { u8 f; char q[0xDB]; } A2;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80052354 */
extern int D_80052354[];
#endif
extern u16 D_80052518[], D_800525B0[], D_80052738[], D_800527CC[];
#ifndef TARGET_PC /* on PC, the code uses port_decls.h's records, whose unk18 fields the first four and last two are */
extern u8 D_8007D7C8[], D_8007E880[], D_800836F0[], D_80083B90[];
extern A D_8007EC60[], D_80082D40[];
extern A2 D_8007EC78[], D_80082D58[];
#endif
extern s16 D_80083FDE;

void func_8002173C(s16 arg) {
    u32 i;
    A *e;
    if (arg != 0) {
#ifdef TARGET_PC
        D_8007D7B0.unk18 &= 0x7F;
        if (D_80052354[D_80083FDE] != 0) D_8007E868.unk18 &= 0x7F;
        if (D_80052738[D_80083FDE] != 0) D_800836D8.unk18 &= 0x7F;
        if (D_800527CC[D_80083FDE] != 0) D_80083B78.unk18 &= 0x7F;
#else
        D_8007D7C8[0] &= 0x7F;
        if (D_80052354[D_80083FDE] != 0) D_8007E880[0] &= 0x7F;
        if (D_80052738[D_80083FDE] != 0) D_800836F0[0] &= 0x7F;
        if (D_800527CC[D_80083FDE] != 0) D_80083B90[0] &= 0x7F;
#endif
        e = D_8007EC60;
        for (i = 0; i < D_80052518[D_80083FDE]; i++, e++) {
            e->f18 &= 0x7F;
        }
        e = D_80082D40;
        for (i = 0; i < D_800525B0[D_80083FDE]; i++, e++) {
            e->f18 &= 0x7F;
        }
    } else {
#ifdef TARGET_PC
        D_8007D7B0.unk18 |= 0x80;
        D_8007E868.unk18 |= 0x80;
        D_800836D8.unk18 |= 0x80;
        D_80083B78.unk18 |= 0x80;
#else
        D_8007D7C8[0] |= 0x80;
        D_8007E880[0] |= 0x80;
        D_800836F0[0] |= 0x80;
        D_80083B90[0] |= 0x80;
#endif
        for (i = 0; i < 0x3D; i++) {
#ifdef TARGET_PC
            D_8007EC60[i].unk18 |= 0x80;
#else
            D_8007EC78[i].f |= 0x80;
#endif
        }
        for (i = 0; i < 9; i++) {
#ifdef TARGET_PC
            D_80082D40[i].unk18 |= 0x80;
#else
            D_80082D58[i].f |= 0x80;
#endif
        }
    }
}

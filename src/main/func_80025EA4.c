#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;
#ifdef TARGET_PC
/* PC: D_80088F11 is inside the object at D_80088F10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80088F10[];
#define D_80088F11 ((u8 (*)[2])(D_80088F10 + 0x1))
#else
extern u8 D_80088F11[][2];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80088748 */
struct W { u8 pad[0x14]; u32 *p; u8 pad2[0xC4]; };
extern struct W D_80088748[];
#endif

s32 func_80025C48(s32 a);

void func_80025EA4(s16 a, s16 b) {
    s16 v = b;
    if (b != (s8)D_80088F11[a][0]) {
#ifdef TARGET_PC
        /* PC: the records are port.h's SceneNode. */
        SceneNode *w = &D_80088748[a];
#else
        struct W *w = &D_80088748[a];
#endif
        if (b != -1) {
#ifdef TARGET_PC
            w->work->key &= ~0x80;
#else
            *w->p &= ~0x80;
#endif
        } else {
            v = -1;
#ifdef TARGET_PC
            w->work->key |= 0x80;
#else
            *w->p |= 0x80;
#endif
        }
        D_80088F11[a][0] = v;
    }
}

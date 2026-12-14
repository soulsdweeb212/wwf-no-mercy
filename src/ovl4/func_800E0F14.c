#include "common.h"

#ifdef TARGET_PC
/* PC: D_800A9462 is inside the object at D_800A945C. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A945C[];
#define D_800A9462 (*(s8 *)(D_800A945C + 0x6))
#else
extern s8 D_800A9462;
#endif
extern s16 D_80154622;
extern s16 D_80154628[];
#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays whose fields these are */
typedef struct { u32 *p; u8 pad[0xD8]; } S;
extern S D_80153A9C[];
extern S D_80153C54[];
#endif

void func_800E0F14(void) {
    u32 i;
#ifdef TARGET_PC
    s32 *q;
#else
    u32 *q;
#endif
    s32 lim = 10;
    if (D_800A9462 == 2) lim = 20;
    if (D_80154622 < lim) {
        for (i = 0; i < 2; i++) {
            D_80154628[i] = -1;
#ifdef TARGET_PC
            q = &D_80153A88[i].work->key;
#else
            q = D_80153A9C[i].p;
#endif
            if (!(*q & 0x80)) {
                *q |= 0x80;
#ifdef TARGET_PC
                D_80153C40[i].work->key |= 0x80;
#else
                *D_80153C54[i].p |= 0x80;
#endif
            }
        }
    }
    D_80154622 = 0;
}

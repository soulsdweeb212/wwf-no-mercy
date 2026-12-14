#include "common.h"

typedef struct {
    s16 id;
    u8 pad2[0x49 - 2];
    u8 flags;
    u8 pad4A[0x58 - 0x4A];
    u8 lo;
    u8 hi;
    u8 pad5A[0x358 - 0x5A];
} P80119258;
extern s32 D_80097EC0;
extern s32 D_80159210;
extern s32 D_80159214;
#ifdef TARGET_PC
/* PC: D_80159A30 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((P80119258 *)(D_80159990 + 0xA0))
#else
extern P80119258 D_80159A30[];
#endif

s32 func_80119258(s32 arg0) {
    s32 n;
    s32 i;
    if (D_80097EC0 & 0x04000000) {
        s32 t = D_80159A30[arg0].flags & 0x10;
        n = D_80159A30[arg0].hi - D_80159A30[arg0].lo - (t == 0);
        return n;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (D_80159A30[i].id != -1) {
            s32 t = D_80159A30[i].flags & 0x10;
            n += t != 0;
        }
    }
    return D_80159210 - D_80159214 + n;
}

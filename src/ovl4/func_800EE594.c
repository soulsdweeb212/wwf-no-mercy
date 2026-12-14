#include "common.h"

typedef struct { s16 f; u8 pad[0x356]; } E;
#ifdef TARGET_PC
/* PC: D_80159A30 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((E *)(D_80159990 + 0xA0))
#else
extern E D_80159A30[];
#endif

u16 func_800EE594(void) {
    s32 r = 0;
    s32 m = 1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_80159A30[i].f != -1) {
            r |= m;
        }
        m <<= 1;
    }
    return r;
}

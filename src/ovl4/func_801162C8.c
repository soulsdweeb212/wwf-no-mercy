#include "common.h"

typedef struct { s16 a; u8 pad[0x47]; u8 f; u8 pad2[0x358-0x4A]; } E;
#ifdef TARGET_PC
/* PC: D_80159A30 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((E *)(D_80159990 + 0xA0))
#else
extern E D_80159A30[];
#endif
u8 func_801162C8(void) {
    u8 r = 0;
    s32 i;
    for (i = 3; i >= 0; i--) {
        r <<= 1;
        if (D_80159A30[i].a != -1) {
            if (!(D_80159A30[i].f & 8)) {
                if (D_80159A30[i].f & 0x10) {
                    r |= 1;
                }
            }
        }
    }
    return r;
}

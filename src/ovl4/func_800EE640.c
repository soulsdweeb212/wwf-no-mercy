#include "common.h"

typedef struct { s16 f; u8 pad[0x356]; } E;
typedef struct { u16 f; u8 pad[0x356]; } G;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((E *)(D_80159990 + 0xA0))
#define D_80159A12 ((G *)(D_80159990 + 0x82))
#else
extern E D_80159A30[];
extern G D_80159A12[];
#endif

u16 func_800EE640(void) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_80159A30[i].f != -1 && (D_80159A12[i].f & 0x400)) {
            r |= 1 << i;
        }
    }
    return r;
}

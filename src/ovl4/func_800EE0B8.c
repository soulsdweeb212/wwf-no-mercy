#include "common.h"

typedef struct { s16 f; u8 pad[0x356]; } E;
typedef struct { s32 f; u8 pad[0x354]; } G;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((E *)(D_80159990 + 0xA0))
#define D_801599A4 ((G *)(D_80159990 + 0x14))
#define D_801599A8 ((G *)(D_80159990 + 0x18))
#else
extern E D_80159A30[];
extern G D_801599A4[];
extern G D_801599A8[];
#endif

s32 func_800EE0B8(void) {
    s32 i;
    s32 v;
    for (i = 0; i < 4; i++) {
        if (D_80159A30[i].f != -1) {
            v = D_801599A4[i].f;
            if (v == 0xD0) return 1;
            if (v == 0xBE && D_801599A8[i].f == 0) return 1;
        }
    }
    return 0;
}

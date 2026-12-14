#include "common.h"

#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((char *)(D_80159990 + 0xA0))
#define D_80159A79 ((char *)(D_80159990 + 0xE9))
#else
extern char D_80159A30[], D_80159A79[];
#endif
u8 func_801162C8(void);
#ifdef TARGET_PC
typedef u8 Pair[2];
typedef struct { char pad[0x344]; SLOT_OF(Pair) t; } S; /* PC: t holds a 4-byte handle of the address */
#else
typedef struct { char pad[0x344]; u8 (*t)[2]; } S;
#endif
void func_80111FE0(S *a0, s32 *a1, s32 *a2) {
    s32 i, sum;
    *a1 = 0;
    sum = 0;
    for (i = 0; i < 30; i++) {
        *a1 += SLOT_PTR(Pair, a0->t)[i][0];
        sum += SLOT_PTR(Pair, a0->t)[i][1];
    }
    if (*a1 == 0) *a2 = 0;
    else *a2 = sum / *a1;
}

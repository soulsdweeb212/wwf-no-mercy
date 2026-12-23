#include "common.h"

#ifdef TARGET_PC
/* PC: the byte at +0xD0 of D_800BD4D0 is the variable D_800BD5A0, and the word at +0x10 of D_8009ED0C the variable
 * D_8009ED1C (D_800BD4D0 has 0xD0 bytes and D_8009ED0C 0xC, as the other programs' tables have them). */
extern s8 D_800BD5A0;
extern s32 D_8009ED1C;
#else
typedef struct S800BD4D0 {
    char pad0[0xD0];
    s8 unkD0;
} S800BD4D0;
typedef struct S8009ED0C {
    char pad0[0x10];
    s32 unk10;
} S8009ED0C;

extern S8009ED0C D_8009ED0C;
extern S800BD4D0 D_800BD4D0;
#endif

void func_80106830_ovl5(void) {
#ifdef TARGET_PC
    /* PC: the two variables named above. */
    D_800BD5A0 = 0x1E;
    D_8009ED1C = 4;
#else
    D_800BD4D0.unkD0 = 0x1E;
    D_8009ED0C.unk10 = 4;
#endif
}

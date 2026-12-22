#include "common.h"

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[0x14];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A8 (+0xD8, the 15 teams) is a variable of its own. */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif

s32 func_801390FC_ovl3(s32 arg0) {
    s32 i;

    for (i = 0; i <= arg0; i++) {
#ifdef TARGET_PC
        /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
        if (D_800BD5A8[i].unk1E == 0) {
#else
        if (D_800BD4D0.unkD8[i].unk1E == 0) {
#endif
            return i;
        }
    }
    return arg0;
}

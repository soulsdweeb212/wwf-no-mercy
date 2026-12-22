#include "common.h"

typedef struct { s16 id; s16 unk2; u8 unk4[8]; } Ent;
typedef struct { u8 pad0[0x128]; Ent ent[0x32]; } S800A9478;
#ifndef TARGET_PC /* on PC, D_80097EC0 is port_decls.h's RunRecord (below) */
typedef struct { u8 pad0[0xF8]; u8 unkF8[0x32][8]; } S80097EC0;
#endif
extern S800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: D_80097EC0 is port_decls.h's RunRecord (0x118 bytes; this file's N64 view runs on to 0x288, over the variables
 * behind it); the 8-byte rows at its +0xF8 are its four RunWrestlerState. */
extern RunRecord D_80097EC0;
#else
extern S80097EC0 D_80097EC0;
#endif
void bcopy(void *, void *, s32);

void func_8010F688_ovl3(s32 arg0, s32 arg1) {
    u8 *dst = D_800A9478.ent[arg0].unk4;

#ifdef TARGET_PC
    /* PC: a RunWrestlerState row (see above) */
    bcopy(D_80097EC0.unkF8[arg1].unk0, dst, 8);
#else
    bcopy(D_80097EC0.unkF8[arg1], dst, 8);
#endif
}

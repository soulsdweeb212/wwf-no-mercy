#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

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
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuScreen Menu;
#else
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
} Menu;
#endif

#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A8 (+0xD8, the 15 teams) is a variable of its own. */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif

s32 func_801390AC_ovl3(void) {
    s32 i;

    for (i = 0; i < 0xF; i++) {
#ifdef TARGET_PC
        /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
        if (D_800BD5A8[i].unk2[0] == 0) {
#else
        if (D_800BD4D0.unkD8[i].unk2[0] == 0) {
#endif
            break;
        }
    }
    return i - ((D_801595A8.unkA == 2) | (i == 0xF));
}

#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifndef TARGET_PC /* on PC, D_80159D0C is screen 21's entries (MenuEntry, port_decls.h) */
typedef struct {
    u8 pad0[0x6AA];
    u16 unk6AA;
} Node;
#endif

typedef struct {
    u8 pad0[8];
    u8 unk8[9];
} Unk80091CA0;

#ifdef TARGET_PC
/* PC: D_80159D0C is a place inside the screens D_80158360 (port_decls.h). */
#define D_80159D0C (D_80158360[21].unk14)
#else
extern Node *D_80159D0C;
#endif
extern Unk80091CA0 D_80091CA0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80133270_ovl3(u8 *);

/* func_80133ABC_ovl3 - name: fieldsChanged()
 *
 * 0 in game modes 0 and 1, else func_80133270_ovl3 of the fields (D_80091CA0 + 8); sets or clears bit 2 of
 * D_80159D0C's +0x6AA by the answer, and returns it.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
s32 func_80133ABC_ovl3(void) {
    s32 n = func_801091F0_ovl3();
    s32 r;

    switch (n) {
    case 0:
    case 1:
        r = 0;
        break;
    default:
        r = func_80133270_ovl3(D_80091CA0.unk8);
        break;
    }
#ifdef TARGET_PC
    /* PC: the N64's +0x6AA from the first entry is the flags (+0x4A) of entry 12 (0x88 bytes an entry on the N64). */
    if (r != 0) {
        D_80159D0C[12].unk4A |= 4;
    } else {
        D_80159D0C[12].unk4A &= ~4;
    }
#else
    if (r != 0) {
        D_80159D0C->unk6AA |= 4;
    } else {
        D_80159D0C->unk6AA &= ~4;
    }
#endif
    return r;
}

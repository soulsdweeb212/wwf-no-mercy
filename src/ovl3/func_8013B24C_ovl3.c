#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Ent;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
    u8 pad80[0x240C];
    u8 unk248C;
} S800A5FB8;

typedef struct {
    u8 pad0[4];
    u8 unk4;
} S8009FDE4;

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
} S800A8788;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

extern S800A9478 D_800A9478;
extern S800A5FB8 D_800A5FB8;
extern S8009FDE4 D_8009FDE4;
extern S800A8788 D_800A8788;
extern S800A10E4 D_800A10E4;
extern u8 D_800A9344[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80138360_ovl3(void);
Ent *func_8013B0E4_ovl3(void);
s32 func_8013B14C_ovl3(s32);
s32 func_80139D24_ovl3(s32, s32, s32);

/* func_8013B24C_ovl3 - name: chooseNextScreen(mode, screen, a, b, fallback)
 *
 * Picks the screen that follows a match or a menu (inferred) and returns it. With mode 0 in a plain game (mode of
 * func_801091F0_ovl3 not 2, D_800A9478 +0x104 bit 0x200 clear, no slot of D_800A5FB8 +0x70 above 0) it asks
 * func_80139D24_ovl3(screen, a, b) unless screen is 9. Otherwise, when a preset match is pending (+0x104 bit 0x100000)
 * it clears it, puts the saved screen and values back and, if func_80138360_ovl3 says 2, starts the next preset
 * (func_8013B0E4_ovl3, itself with mode 5). The list D_800A9344 is ended with 0xFF at the count it reached.
 *
 * Worth knowing:
 *   - The local k is always 0, so the branch that calls func_8013B14C_ovl3 never runs (the code still tests it).
 *   - Overlay 1's func_800EA774_ovl1 calls it (the save menu's state, inferred).
 */
s32 func_8013B24C_ovl3(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 k = 0; /* always 0, the ROM tests it all the same */
    s32 r;
    s32 n;

    if (arg0 == 0 && func_801091F0_ovl3() != 2 && !(D_800A9478.unk104 & 0x200) && D_800A5FB8.unk70[0] <= 0 &&
        D_800A5FB8.unk70[1] <= 0 && D_800A5FB8.unk70[2] <= 0 && D_800A5FB8.unk70[3] <= 0) {
        if (arg1 != 9) {
            arg4 = func_80139D24_ovl3(arg1, arg2, arg3);
        }
    } else {
        if (arg0 == 0 && (D_800A9478.unk104 & 0x100000)) {
            n = 0;
            if (func_80138360_ovl3() == 2) {
                D_800A9344[0] = func_8013B0E4_ovl3()->unk0;
                n = func_8013B24C_ovl3(5, 1, 0, 0, 0);
            }
            arg2 = D_800A5FB8.unk248C;
            arg1 = D_8009FDE4.unk4;
            arg3 = D_800A8788.unk20;
            D_800A10E4.unk8 = 0;
            D_800A9478.unk104 &= ~0x100000;
        } else {
            n = 0;
            k = 0;
        }
        D_800A9344[n] = 0xFF;
        r = -((n != 0) & (k == 0));
        if (k != 0) {
            D_800A5FB8.unk248C = arg2;
            D_8009FDE4.unk4 = arg1;
            D_800A8788.unk20 = arg3;
            arg4 = func_8013B14C_ovl3(k - 1);
        } else if (r < 0 || arg1 != 9) {
            arg4 = func_80139D24_ovl3(arg1, arg2, arg3);
        }
    }
    return arg4;
}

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
    s32 unk70[2];
} Unk800A5FB8;

Ent *func_8013B0A4_ovl3();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
void func_801347B0_ovl3(s32, s32, s32);
void func_80134800_ovl3(s32, s32, s32);
void func_80133FBC_ovl3(void);
void func_80135728_ovl3(s32);
void func_80136784_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80144FE0_ovl3 */
s32 func_80144FE0_ovl3(s32);
#endif
extern S800A9478 D_800A9478;
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern Unk800A5FB8 D_800A5FB8;

/* func_8013B14C_ovl3 - name: startPresetMatch(code)
 *
 * Sets up a match from the preset row of D_8015051C whose code is code (func_8013B0A4_ovl3): clears the match kind in
 * D_800A9478's flags (+0x104, low 12 bits) and sets bit 0x100000 with kind 2 (row byte 3 low nibble 1) or kind 1,
 * puts the row's wrestlers into the slots (func_801347B0_ovl3, func_80134800_ovl3; byte 2 for the second wrestler
 * only in a tag match, flag bit 2), runs the set-up (func_80133FBC_ovl3, func_80135728_ovl3, func_80136784_ovl3) and
 * returns the next menu state, func_80144FE0_ovl3(0x3E).
 *
 * Worth knowing:
 *   - Bytes 1 and 2 of the row are wrestler numbers that func_8000AE38 turns into ids (inferred).
 */
s32 func_8013B14C_ovl3(s32 arg0) {
    Ent *e = func_8013B0A4_ovl3(arg0);

    D_800A9478.unk104 &= ~0xFFF;
    if ((e->unk3 & 0xF) == 1) {
        D_800A9478.unk104 |= 0x100002;
    } else {
        D_800A9478.unk104 |= 0x100001;
    }
    if (D_800A4038[0] == func_8000AE38(e->unk2)) {
        func_801347B0_ovl3(1, D_800A4038[0], D_800A8958[0]);
    } else {
        D_800A5FB8.unk70[1] = 1;
    }
    func_80134800_ovl3(0, func_8000AE38(e->unk1), 0);
    if (D_800A9478.unk104 & 2) {
        func_80134800_ovl3(1, func_8000AE38(e->unk2), 0);
    }
    func_80133FBC_ovl3();
    func_80135728_ovl3(0);
    func_80136784_ovl3(1);
    return func_80144FE0_ovl3(0x3E);
}

#include "common.h"

typedef struct {
    u8 pad0[0x11];
    u8 unk11;
    u8 pad12[0x1A];
    u16 unk2C;
    u16 unk2E;
    u8 pad30[0xC];
    s8 unk3C;
    s8 unk3D;
} Unk80097EC0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A10_ovl1 (it takes a u32) */
void func_800D9A10_ovl1(u8);
#endif
void func_800E2C44_ovl1(void);
void func_800E665C_ovl1(s32, u16, s32, u16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ECEC8_ovl1 */
s32 func_800ECEC8_ovl1(u8);
#endif
extern Unk80097EC0 D_80097EC0;
extern u8 D_800F8DBC[];

/* func_800ED210_ovl1 - name: openRowAndKeepPick()
 *
 * Opens the run's row D_80097EC0 + 0x11 if it is not open yet (func_800D9A10_ovl1, func_800E2C44_ovl1), then keeps the
 * run's two wrestlers and costumes for that row (setPairPick).
 */
void func_800ED210_ovl1(void) {
    s32 pad[8];

    if (func_800ECEC8_ovl1(D_80097EC0.unk11) == 0) {
        func_800D9A10_ovl1(D_800F8DBC[D_80097EC0.unk11]);
        func_800E2C44_ovl1();
    }
    func_800E665C_ovl1(D_80097EC0.unk11, D_80097EC0.unk2C, D_80097EC0.unk3C, D_80097EC0.unk2E, D_80097EC0.unk3D);
}

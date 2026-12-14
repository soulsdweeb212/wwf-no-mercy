#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0xB0];
    s16 unkCC;
    char padCE[0x52];
    f32 unk120[3];
} Man;
typedef struct Task {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(Man) unk2C;
} Task;
extern s32 D_8014D1D8[];
extern u16 D_8014D218[];
s32 func_8012EC28(f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
s32 func_800EBA84(Man *, s32, s32, s32);
void func_800EB6D4(Man *, s32);
#endif
u16 func_80131E08(Task *, u16, s32);

void func_8011F470(Task *arg0) {
    s32 side;

    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        side = func_8012EC28(SLOT_PTR(Man, arg0->unk2C)->unk120);
        if (arg0->unk0 == 2) {
            switch (side) {
            case 1:
                side = 2;
                break;
            case 0:
                side = 3;
                break;
            }
        } else {
            switch (side) {
            case 2:
                side = 1;
                break;
            case 3:
                side = 0;
                break;
            }
        }
        SLOT_PTR(Man, arg0->unk2C)->unkCC = side;
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        break;
    case 1:
        func_800EBA84(SLOT_PTR(Man, arg0->unk2C), D_8014D1D8[SLOT_PTR(Man, arg0->unk2C)->unkCC], 0x155, 0);
        if (D_8014D218[SLOT_PTR(Man, arg0->unk2C)->unkCC] & func_80131E08(arg0, D_8014D218[SLOT_PTR(Man, arg0->unk2C)->unkCC], 2)) {
            func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x6E);
        }
        break;
    }
}

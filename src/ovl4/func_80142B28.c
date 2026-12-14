#include "common.h"

typedef struct Man {
    char pad0[0x3C];
    s32 unk3C;
    char pad40[0x82 - 0x40];
    u16 unk82;
    char pad84[0xEF - 0x84];
    u8 unkEF;
    char padF0[0xFC - 0xF0];
    f32 unkFC;
    f32 unk100;
    f32 unk104;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;
typedef struct Near {
    s32 id;
    f32 dist;
} Near;
typedef struct Item {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x20 - 0x1C];
    u16 unk20;
    char pad22[0x48 - 0x22];
    f32 unk48;
    char pad4C[0xB4 - 0x4C];
} Item;
extern Item D_8016AE10[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 and func_80142CB4 */
void func_80142CB4(f32 *, Near *);
void func_800EB5E0(Man *, s32);
#endif

s32 func_80142B28(Task *arg0) {
    Near list[8];
    Item *item;
    f32 y;
    s32 i;

    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
        return 0;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unkEF & 1) {
        func_800EB5E0(SLOT_PTR(void, arg0->unk2C), (func_80142E24(SLOT_PTR(void, arg0->unk2C)) == 3) ? 0x8D : 0x8F);
        return 1;
    }
    func_80142CB4(&SLOT_PTR(Man, arg0->unk2C)->unkFC, list);
    for (i = 0; list[i].id != -1; i++) {
        if (list[i].dist < 100.0) {
            item = &D_8016AE10[list[i].id];
            y = item->unk48;
            if (item->unk20 & 0x100) {
                y -= 124.0;
            }
            y -= SLOT_PTR(Man, arg0->unk2C)->unk100;
            if (y > -15.0 && y < 80.0 && item->unk14 == -1 && item->unk18 == -1) {
                SLOT_PTR(Man, arg0->unk2C)->unk3C = list[i].id;
                func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0x8C);
                return 1;
            }
        }
    }
    return 0;
}

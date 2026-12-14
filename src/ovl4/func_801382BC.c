#include "common.h"

typedef struct Man {
    char pad0[0xC];
    s32 unkC;
    char pad10[4];
    s32 unk14;
    char pad18[0x48];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
    char padEA[8];
    u8 unkF2;
    char padF3[0x265];
} Man;                                  /* 0x358 */
typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
} Task;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern Man D_80159990[];
extern u16 D_8014D218[];
extern u16 D_8014D228[];

s32 func_801381E0(Man *);
s32 func_801384A0(Man *, Man *);
void func_801384E4(Man *, Man *, s32);

s32 func_801382BC(Task *arg0) {
    Man *partner;
    s32 side;

    if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && SLOT_PTR(Man, arg0->unk2C)->unkC != SLOT_PTR(Man, arg0->unk2C)->unk9E) {
        partner = &D_80159990[SLOT_PTR(Man, arg0->unk2C)->unkC];
        if ((SLOT_PTR(Man, arg0->unk2C)->unk82 & 1) && (SLOT_PTR(Man, arg0->unk2C)->unkE9 & 0x10)) {
            if (func_801381E0(partner) && func_801384A0(SLOT_PTR(Man, arg0->unk2C), partner)) {
                if ((partner->unkF2 & 8) && (arg0->unk20 & D_8014D218[partner->unk60])) {
                    func_801384E4(SLOT_PTR(Man, arg0->unk2C), partner, 0);
                    return 1;
                }
                if (partner->unkF2 & 0x10) {
                    side = ((SLOT_PTR(Man, arg0->unk2C)->unkE9 & 0x20) == 0) * 2;
                    if ((arg0->unk20 & D_8014D228[side]) == D_8014D228[side]) {
                        func_801384E4(SLOT_PTR(Man, arg0->unk2C), partner, 1);
                        return 1;
                    }
                }
            }
        }
        if (!(SLOT_PTR(Man, arg0->unk2C)->unkE9 & 0x10)) {
            if (func_801381E0(SLOT_PTR(Man, arg0->unk2C)) && func_801384A0(SLOT_PTR(Man, arg0->unk2C), partner)) {
                if (partner->unk14 == 1 && (partner->unk82 & 1)) {
                    if (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0xA) {
                        func_801384E4(SLOT_PTR(Man, arg0->unk2C), partner, 1);
                        return 1;
                    }
                    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
                        func_801384E4(SLOT_PTR(Man, arg0->unk2C), partner, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

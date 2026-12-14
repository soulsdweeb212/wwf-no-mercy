#include "common.h"

typedef struct { u8 p0[0x34]; u32 unk34; } Sub;
typedef struct {
    u8 p0[0x18]; s32 unk18;
    u8 p1C[0x60 - 0x1C]; s32 unk60;
    u8 p64[0x74 - 0x64]; s32 unk74;
    u8 p78[0x82 - 0x78]; u16 unk82;
    u8 p84[0x8A - 0x84]; u16 unk8A;
    u8 p8C[0xA2 - 0x8C]; s16 unkA2;
    u8 pA4[0x10C - 0xA4]; s32 unk10C;
    u8 p110[0x2E4 - 0x110]; SLOT_OF(Sub) unk2E4;
} Obj;
typedef struct { u8 p0[0x2C]; SLOT_OF(Obj) unk2C; } Arg;
extern s32 D_8014D1E8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_801250C4, func_8012C00C and func_8012C928 */
extern void func_800EB6D4(Obj *, s32);
extern s32 func_801250C4(Obj *);
extern void func_8012C00C(Obj *, f32);
extern void func_8012C928(Obj *, f32, s32, s32);
#endif
extern s32 func_8012E040(s32);
extern void func_8012F660(Arg *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848(Obj *, s32, s32);
#endif

void func_8010FB2C(Arg *arg0) {
    s32 a1;
    func_8012C928(SLOT_PTR(Obj, arg0->unk2C), 2.0f, 0, 0xFFFFE);
    switch (SLOT_PTR(Obj, arg0->unk2C)->unk18) {
    case 0:
        a1 = 0x326B;
        if (SLOT_PTR(Obj, arg0->unk2C)->unk82 & 2) {
            SLOT_PTR(Obj, arg0->unk2C)->unk10C = D_8014D1E8[SLOT_PTR(Obj, arg0->unk2C)->unk60];
        } else {
            a1 = 0x2E55;
            if (!(SLOT_PTR(Obj, arg0->unk2C)->unk8A & 2)) {
                if (func_8012E040(0x12C) != 0) {
                    if (func_8012E040(0x1F4) != 0) {
                        SLOT_PTR(Obj, arg0->unk2C)->unk74 = 0x100000;
#ifdef TARGET_PC
                        /* PC: the N64 call leaves func_801250C4's second argument unset. unk74 is 0x100000 here, and
                         * for that func_801250C4 sets it itself before it reads it: the PC can pass any value. */
                        func_8012F848(SLOT_PTR(Obj, arg0->unk2C), func_801250C4(SLOT_PTR(struct Man, arg0->unk2C), 0), 3);
#else
                        func_8012F848(arg0->unk2C, func_801250C4(arg0->unk2C), 3);
#endif
                        SLOT_PTR(Obj, arg0->unk2C)->unk18 = 2;
                        return;
                    }
                    SLOT_PTR(Obj, arg0->unk2C)->unk74 = 0x190000;
                    func_800EB6D4(SLOT_PTR(Obj, arg0->unk2C), 0x35);
                    return;
                }
                a1 = (-((SLOT_PTR(Sub, SLOT_PTR(Obj, arg0->unk2C)->unk2E4)->unk34 & 0x400) != 0) & 0x2E55) | 0x2E54;
            }
        }
        func_8012F848(SLOT_PTR(Obj, arg0->unk2C), a1, 3);
        SLOT_PTR(Obj, arg0->unk2C)->unk18++;
        return;
    case 1:
        func_8012C00C(SLOT_PTR(Obj, arg0->unk2C), 4.0f);
        if (SLOT_PTR(Obj, arg0->unk2C)->unkA2 <= 0) {
            func_800EB6D4(SLOT_PTR(Obj, arg0->unk2C), 1);
        }
        return;
    case 2:
        SLOT_PTR(Obj, arg0->unk2C)->unk8A |= 0x2000;
        func_8012C00C(SLOT_PTR(Obj, arg0->unk2C), 4.0f);
        func_8012F660(arg0, 0x200);
        break;
    }
}

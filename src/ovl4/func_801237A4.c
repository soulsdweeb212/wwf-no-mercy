#include "common.h"

typedef struct { u8 p0[4]; s16 unk4; } Sub;
typedef struct {
    u8 p0[0x18]; s32 unk18;
    u8 p1C[8]; s32 unk24;
    u8 p28[0xA4 - 0x28]; s16 unkA4;
    u8 pA6[0xED - 0xA6]; u8 unkED;
    u8 pEE[0x2F0 - 0xEE]; u8 unk2F0;
    u8 p2F1[0x310 - 0x2F1]; SLOT_OF(Sub) unk310;
} Obj;
typedef struct { s32 unk0; u8 p4[0x28]; SLOT_OF(Obj) unk2C; } Arg;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
extern void func_800EB948(Obj *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_800EC698 */
extern void func_800EBA84(Obj *, s32, s32, s32);
extern void func_800EC698(Obj *, s32, s32);
#endif
extern s32 func_8012069C(Obj *, s32, s32);
extern void func_80121330(Obj *, s32, s32);
extern void func_80122B18(Obj *);
extern void func_8012C0D8(Obj *);
extern void func_8012F660(Arg *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80130878 */
extern void func_8012F848(Obj *, s32, s32);
extern s32 func_80130878(Obj *, s32);
#endif

void func_801237A4(Arg *arg0) {
    s32 a2;
    s32 v;
    switch (SLOT_PTR(Obj, arg0->unk2C)->unk18) {
    case 0:
        if (SLOT_PTR(Obj, arg0->unk2C)->unkED & 0x10) {
            a2 = 0xBE;
        } else if (SLOT_PTR(Obj, arg0->unk2C)->unkED & 0x20) {
            a2 = 0xBC;
        } else {
            a2 = 0xBA;
        }
        func_800EC698(SLOT_PTR(void, arg0->unk2C), arg0->unk0, a2);
        func_800EB948(SLOT_PTR(Obj, arg0->unk2C), 2);
        break;
    case 1:
        func_800EC698(SLOT_PTR(void, arg0->unk2C), arg0->unk0, SLOT_PTR(Sub, SLOT_PTR(Obj, arg0->unk2C)->unk310)->unk4);
        SLOT_PTR(Obj, arg0->unk2C)->unk18++;
    case 2:
        func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(void, arg0->unk2C), 0), 3);
        SLOT_PTR(Obj, arg0->unk2C)->unk18++;
    case 3:
        D_80162A7C &= ~D_8014DB60[arg0->unk0];
        if (SLOT_PTR(Obj, arg0->unk2C)->unkA4 < (SLOT_PTR(Obj, arg0->unk2C)->unk2F0 >> 1)) {
            func_800EBA84(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Obj, arg0->unk2C)->unk24, 0x16, 0);
        } else if (SLOT_PTR(Obj, arg0->unk2C)->unkA4 < SLOT_PTR(Obj, arg0->unk2C)->unk2F0) {
            func_800EBA84(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Obj, arg0->unk2C)->unk24, 0xB, 0);
        }
        v = func_8012069C(SLOT_PTR(Obj, arg0->unk2C), 0, 1);
        if (v != -1) {
            SLOT_PTR(Obj, arg0->unk2C)->unk18++;
            func_80121330(SLOT_PTR(Obj, arg0->unk2C), v, 2);
        }
    case 4:
        func_8012C0D8(SLOT_PTR(Obj, arg0->unk2C));
        func_80122B18(SLOT_PTR(Obj, arg0->unk2C));
        func_8012F660(arg0, 0);
        break;
    }
}

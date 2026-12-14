#include "common.h"

typedef struct { s32 x, y, z; } V3i;
typedef struct {
    u8 p0[0x18]; s32 unk18;
    u8 p1C[0x94 - 0x1C]; u16 unk94;
    u8 p96[0xB4 - 0x96]; s16 unkB4;
    u8 pB6[0xCC - 0xB6]; s16 unkCC;
    u8 pCE[0xE4 - 0xCE]; u8 unkE4;
    u8 pE5[0xEC - 0xE5]; u8 unkEC;
    u8 pED[0xFC - 0xED]; V3i unkFC;
    u8 p108[4]; s32 unk10C;
} Obj;
typedef struct { u8 p0[0x14]; s32 unk14; u8 p18[0x22 - 0x18]; u16 unk22; u8 p24[8]; SLOT_OF(Obj) unk2C; } Arg;
extern V3i D_801460D0[];
extern s32 D_8014D208[];
extern u8 D_8016B599;
extern s16 func_8011241C(Obj *, s32, s32);
extern void func_8012F660(Arg *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848(Obj *, s32, s32);
#endif
extern void func_80132C30(Obj *, s32, s32);
extern s32 func_80132E24(Obj *, u16);

void func_8010ED30(Arg *arg0) {
    Obj *o;
    switch (SLOT_PTR(Obj, arg0->unk2C)->unk18) {
    case 0:
        SLOT_PTR(Obj, arg0->unk2C)->unkB4 = func_8011241C(SLOT_PTR(Obj, arg0->unk2C), 0, 7);
        SLOT_PTR(Obj, arg0->unk2C)->unkE4 = 0;
        func_80132C30(SLOT_PTR(Obj, arg0->unk2C), 0, 0);
        SLOT_PTR(Obj, arg0->unk2C)->unk18++;
    case 1:
        SLOT_PTR(Obj, arg0->unk2C)->unkFC = D_801460D0[SLOT_PTR(Obj, arg0->unk2C)->unkCC];
        SLOT_PTR(Obj, arg0->unk2C)->unk10C = D_8014D208[SLOT_PTR(Obj, arg0->unk2C)->unkCC];
        func_8012F848(SLOT_PTR(Obj, arg0->unk2C), 0x2F2C, 0);
        SLOT_PTR(Obj, arg0->unk2C)->unkE4++;
        SLOT_PTR(Obj, arg0->unk2C)->unk18++;
    case 2:
        SLOT_PTR(Obj, arg0->unk2C)->unkEC |= 8;
        if (D_8016B599 & 0x40) {
            o = SLOT_PTR(Obj, arg0->unk2C);
            if (o->unk94 & 4) {
                func_8012F848(o, 0x2F31, 2);
                SLOT_PTR(Obj, arg0->unk2C)->unk18++;
                return;
            }
        }
        if (func_80132E24(SLOT_PTR(Obj, arg0->unk2C), arg0->unk22) != 0) {
            if (arg0->unk14 != 0) {
                SLOT_PTR(Obj, arg0->unk2C)->unkB4 = 0;
                return;
            }
            o = SLOT_PTR(Obj, arg0->unk2C);
            func_8012F848(o, 0x2F31, 2);
            SLOT_PTR(Obj, arg0->unk2C)->unk18++;
        }
        return;
    case 3:
        func_8012F660(arg0, 0);
        break;
    }
}

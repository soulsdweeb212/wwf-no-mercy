#include "common.h"

typedef struct { u8 pad[0x24]; u16 unk24; } Unk348;

typedef struct P {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x60 - 0x1C];
    s32 unk60;
    u8 pad64[0x82 - 0x64];
    u16 unk82;
    u16 unk84;
    u8 pad86[0xA2 - 0x86];
    s16 unkA2;
    u8 padA4[0xAE - 0xA4];
    s16 unkAE;
    u8 padB0[0xCC - 0xB0];
    s16 unkCC;
    u8 padCE[2];
    s16 unkD0;
    s16 unkD2;
    u8 padD4[0xF7 - 0xD4];
    u8 unkF7;
    u8 padF8[0x348 - 0xF8];
    SLOT_OF(Unk348) unk348;
} P;

typedef struct {
    u8 pad0[0x22];
    u16 unk22;
    u8 pad24[0x2C - 0x24];
    SLOT_OF(P) unk2C;
    SLOT_OF(P) unk30;
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_80134420(P *, s32, s32);
void func_8012F848(P *, s32, s32);
#endif
s32 func_801356A4(P *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(P *, s32);
#endif
void func_8012F660(Obj *, s32);

void func_800EF950(Obj *a) {
    switch (SLOT_PTR(P, a->unk2C)->unk18) {
    case 0:
        func_80134420(SLOT_PTR(P, a->unk2C), 0, 0);
        func_8012F848(SLOT_PTR(P, a->unk2C), 0x3238, 2);
        SLOT_PTR(P, a->unk2C)->unkD0 = (0x8C - SLOT_PTR(P, a->unk2C)->unkAE) / 8;
        SLOT_PTR(P, a->unk2C)->unkD2 = 0;
        SLOT_PTR(P, a->unk2C)->unkCC = SLOT_PTR(Unk348, SLOT_PTR(P, a->unk2C)->unk348)->unk24 - 1;
        SLOT_PTR(P, a->unk2C)->unk18++;
    case 1:
        if (func_801356A4(SLOT_PTR(P, a->unk2C), 0)) {
            SLOT_PTR(P, a->unk2C)->unk18++;
        }
        break;
    case 2:
        if (SLOT_PTR(P, a->unk2C)->unkA2 == 1) {
            func_8012F848(SLOT_PTR(P, a->unk2C), 0x3239, 1);
            SLOT_PTR(P, a->unk2C)->unk18++;
        }
        break;
    case 3:
        if (SLOT_PTR(P, a->unk2C)->unkA2 == 1) {
            if (!(SLOT_PTR(P, a->unk2C)->unk84 & 1)) {
                func_8012F848(SLOT_PTR(P, a->unk2C), 0x323A, 3);
                SLOT_PTR(P, a->unk2C)->unk18++;
                break;
            }
            SLOT_PTR(P, a->unk2C)->unk84 &= ~1;
        }
        if (a->unk22 & 0xC031) {
            SLOT_PTR(P, a->unk2C)->unk84 |= 1;
            SLOT_PTR(P, a->unk2C)->unkD2++;
#ifdef TARGET_PC
            /* PC: the same text on more lines, because the macros of port.h make it long. */
            if (SLOT_PTR(P, a->unk2C)->unkD2 % 6 == 0 && (SLOT_PTR(P, a->unk30)->unk82 & 0x400) &&
                SLOT_PTR(P, a->unk30)->unk60 == SLOT_PTR(P, a->unk2C)->unkCC) {
#else
            if (a->unk2C->unkD2 % 6 == 0 && (a->unk30->unk82 & 0x400) && a->unk30->unk60 == a->unk2C->unkCC) {
#endif
                func_8011D05C(SLOT_PTR(P, a->unk2C), 1);
                func_8011D05C(SLOT_PTR(P, a->unk30), -1);
            }
            if (SLOT_PTR(P, a->unk2C)->unkD2 > SLOT_PTR(P, a->unk2C)->unkD0) {
                SLOT_PTR(P, a->unk2C)->unkF7 |= 1;
                SLOT_PTR(P, a->unk2C)->unkD2 = 0;
            }
        }
        break;
    case 4:
        func_8012F660(a, 0);
        break;
    }
}

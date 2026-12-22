#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_801595B2_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_801595B2 D_801595B2_ovl3
#endif

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x5A];
    u16 unk5A;
    u8 pad5C[8];
    ItemDef *unk64;
} Part;

extern s16 D_800457A4;
extern u16 D_801595B2;
extern u16 D_80159F72;
extern u16 D_80106644;
extern s8 D_80158168;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_801104A0_ovl3(s32, s32, s32);
void func_801450E4_ovl3(Part *, s32, s32);

s32 func_80110504_ovl3(Part *part) {
    s32 up;

    if (part->unk5A != 0) {
        if (func_801104A0_ovl3(0xF0CF, 0, 0) < 0) {
            func_801450E4_ovl3(part, part->unk5A, 0);
            return 0;
        }
    }
    up = 0;
    if (part->unk64->unk12 == 0x41F) {
        if (func_801091F0_ovl3() != 0xC) {
            func_801104A0_ovl3(0xF0D0, 0, part->unk5A);
        }
        return -1;
    }
    switch (D_800457A4) {
        case 15:
            if (D_801595B2 == 2 && D_80106644 != 0x101 && D_80106644 != 0x102) {
                func_801104A0_ovl3(0xF0D1, 0, up);
            }
            break;
        case 10:
            if (D_80106644 >= 0x85 && D_80106644 <= 0x87) {
                func_801104A0_ovl3(0xF0D1, 0, -1);
            }
            break;
        case 18:
            if (func_801091F0_ovl3() == 10) {
                func_801104A0_ovl3(0xF0D2, 0, up);
            }
            break;
        case 21:
            if (D_80158168 == 0) {
                func_801104A0_ovl3(0xF0D3, 0, up);
            } else if (func_801091F0_ovl3() != 2 || D_801595B2 == 1) {
                func_801104A0_ovl3(0xF0D2, 0, up);
            }
            break;
        case 5:
        case 9:
            if (func_801091F0_ovl3() == 2) {
                break;
            }
        case 6:
        case 7:
        case 12:
            func_801104A0_ovl3(0xF0D2, 0, up);
            break;
        case 23:
            if (D_80159F72 == 1) {
                func_801104A0_ovl3(0xF0D1, 0, up);
            }
            break;
    }
    return -1;
}

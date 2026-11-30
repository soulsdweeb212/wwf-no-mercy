#include "common.h"

void bzero(void *, s32);
extern u16 D_801470B4[];
extern u16 D_801470BC[];
extern u8 D_801470CC[];
extern u8 D_801470D0[];
extern u8 D_801470D8[];

/* Fills the 0x3F costume bytes at arg0 from the choices in the text record arg1. */
void func_80106BEC_ovl5(u8 *arg0, u8 *arg1) {
    u16 i;
    u16 c;

    bzero(arg0, 0x3F);
    arg0[0] = 2;
    arg0[0x3C] = 0x54;
    switch (arg1[0x38]) {
    case 0:
        arg0[0xF] = 0x6E;
        arg0[0x12] = 1;
        break;
    case 1:
        arg0[0xC] = 1;
        arg0[0xF] = 0x65;
        arg0[0x18] = 0x15;
        break;
    case 2:
        arg0[0xF] = 0x72;
        arg0[0x12] = 9;
        arg0[0x15] = 7;
        break;
    case 3:
        arg0[0xC] = 1;
        arg0[0xF] = 0x6A;
        arg0[0x12] = 0xF;
        arg0[0x18] = 0xC;
        break;
    case 4:
        arg0[0xF] = 0x58;
        arg0[0x12] = 3;
        arg0[0x15] = 0xC;
        break;
    case 5:
        arg0[0xC] = 1;
        arg0[0xF] = 0x63;
        arg0[0x12] = 2;
        arg0[0x15] = 0x25;
        arg0[0x18] = 7;
        break;
    }
    switch (arg1[0x39]) {
    case 0:
        arg0[0x21] = 1;
        arg0[0x24] = 1;
        break;
    case 1:
        arg0[0x1E] = 2;
        arg0[0x27] = 4;
        arg0[6] = 0x5C;
        break;
    case 2:
        arg0[0x1E] = 3;
        arg0[6] = 0x57;
        break;
    case 3:
        arg0[0x27] = 1;
        arg0[0x21] = 2;
        arg0[0x24] = 2;
        arg0[6] = 0x5D;
        break;
    case 4:
        arg0[0x27] = 1;
        arg0[0x21] = 1;
        arg0[0x24] = 1;
        arg0[6] = 0x5E;
        break;
    }
    switch (arg1[0x3A]) {
    case 0:
        arg0[3] = 0x21;
        arg0[0x2A] = 1;
        arg0[0x2D] = 1;
        arg0[0x30] = 0x10;
        break;
    case 1:
        arg0[3] = 0xF;
        arg0[0x2A] = 1;
        arg0[0x2D] = 1;
        arg0[0x30] = 0x3E;
        break;
    case 2:
        arg0[3] = 0x4F;
        arg0[0x30] = 0x2D;
        break;
    case 3:
        arg0[3] = 0x73;
        arg0[0x30] = 0x22;
        break;
    case 4:
        arg0[3] = 0x2C;
        arg0[0x30] = 0x3F;
        break;
    }
    c = arg1[0x3B] | (arg1[0x3C] << 8);
    for (i = 0; i < 3; i++) {
        if (c == D_801470B4[i]) {
            arg0[1] = D_801470CC[i];
            break;
        }
    }
    c = arg1[0x3D] | (arg1[0x3E] << 8);
    for (i = 0; i < 8; i++) {
        if (c == D_801470BC[i]) {
            arg0[0x13] = D_801470D0[i];
            arg0[0x16] = D_801470D0[i];
            break;
        }
    }
    c = arg1[0x3F] | (arg1[0x40] << 8);
    for (i = 0; i < 8; i++) {
        if (c == D_801470BC[i]) {
            arg0[7] = D_801470D8[i];
            arg0[0x22] = D_801470D8[i];
            arg0[0x25] = D_801470D8[i];
            arg0[0x1F] = D_801470D8[i];
            arg0[0x28] = D_801470D8[i];
            break;
        }
    }
    c = arg1[0x41] | (arg1[0x42] << 8);
    for (i = 0; i < 8; i++) {
        if (c == D_801470BC[i]) {
            arg0[4] = D_801470D8[i];
            arg0[0x2B] = D_801470D8[i];
            arg0[0x2E] = D_801470D8[i];
            arg0[0x31] = D_801470D8[i];
            break;
        }
    }
}

#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x82];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
} Man;

extern s16 D_80159450[4];
extern u16 D_80159458[4];

s32 func_801128C8(Man *, Man *, s32);

#ifdef TARGET_PC
s32 func_80132FFC(void *arg0, s32 buttons, s32 attack, s32 mode) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    Man *man = arg0;
#else
s32 func_80132FFC(Man *man, s32 buttons, s32 attack, s32 mode) {
#endif
    s32 ready;
    s32 bits;
    s32 kind;

    ready = 0;
    switch (mode) {
    case 0:
        D_80159458[man->unk9E] &= 0xFFFE;
        break;
    case 1:
        if (attack & 0x8030) {
            D_80159450[man->unk9E] = 0;
            if (attack & 0x10) {
                bits = 8;
            } else if (attack & 0x20) {
                bits = 0x10;
            } else {
                bits = 4;
            }
            D_80159458[man->unk9E] = bits;
        }
        if (buttons & 0x8030) {
            if (((buttons & 0x10) && (D_80159458[man->unk9E] & 8)) ||
                ((buttons & 0x20) && (D_80159458[man->unk9E] & 0x10)) ||
                ((buttons & 0x8000) && (D_80159458[man->unk9E] & 4))) {
                D_80159450[man->unk9E]++;
            }
        } else {
            D_80159458[man->unk9E] = 0;
        }
        D_80159458[man->unk9E] |= 1;
        bits = 0;
        switch (man->unk14) {
        case 0x32:
            bits = (man->unk18 == 1) ? 0x20 : 0x40;
            break;
        case 0x33:
            bits = 0x100;
            break;
        case 0x35:
            bits = 0x80;
            break;
        }
        D_80159458[man->unk9E] |= bits;
        break;
    case 3:
        if ((D_80159458[man->unk9E] & 0x10) && D_80159450[man->unk9E] < 3) {
            ready = 2;
        }
        break;
    case 4:
        if ((D_80159458[man->unk9E] & 4) && D_80159450[man->unk9E] < 3) {
            ready = 2;
        }
        break;
    case 2:
        if ((D_80159458[man->unk9E] & 8) && D_80159450[man->unk9E] < 3) {
            ready = 2;
        }
        break;
    }
    if (man->unkE9 & 1) {
        return 0;
    }
    if (ready == 0) {
        return 0;
    }
    if (D_80159458[man->unk9E] & 1) {
        if (D_80159458[man->unk9E] & 0x20) {
            kind = 0xC;
        }
        if (D_80159458[man->unk9E] & 0x40) {
            kind = 0xD;
        }
        if (D_80159458[man->unk9E] & 0x80) {
            kind = 0xE;
        }
        if (D_80159458[man->unk9E] & 0x100) {
            kind = 0xF;
        }
        if (func_801128C8(man, NULL, kind)) {
            return 1;
        }
    }
    return 0;
}

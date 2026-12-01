#include "common.h"

typedef struct Man {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x26A];
    u8 unk2EE;
} Man;

void func_801300F0(Man *man) {
    switch (man->unk2EE) {
    case 1:
        man->unk82 = (man->unk82 & 0xF800) | 1;
        break;
    case 2:
        man->unk82 = (man->unk82 & 0xF800) | 4;
        break;
    case 3:
        man->unk82 = (man->unk82 & 0xF800) | 2;
        break;
    case 6:
        man->unk82 = (man->unk82 & 0xF800) | 0x400;
        break;
    case 7:
        man->unk82 = (man->unk82 & 0xFBE0) | 0x20;
        break;
    }
}

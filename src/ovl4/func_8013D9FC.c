#include "common.h"

typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x34];
    u16 unk98;
    char pad9A[4];
    u16 unk9E;
} Man;

s32 func_80137D90(Man *);

s32 func_8013D9FC(Man *man) {
    s32 button;

    if (func_80137D90(man)) {
        return 1;
    }
    button = 0;
    if (man->unk9E & 2) {
        switch (man->unk60) {
        case 0:
            button = 0x200;
            break;
        case 1:
            button = 0x400;
            break;
        }
    } else {
        switch (man->unk60) {
        case 2:
            button = 0x100;
            break;
        case 3:
            button = 0x800;
            break;
        }
    }
    return (button & man->unk98) == 0;
}

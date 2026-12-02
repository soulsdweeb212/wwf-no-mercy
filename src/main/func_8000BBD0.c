#include "common.h"

typedef struct Info {
    char pad0[0x4C];
    u8 unk4C;
} Info;

Info *func_8000B530();

u8 func_8000BBD0(void) {
    return func_8000B530()->unk4C;
}

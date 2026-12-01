#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1[9];
} Row;

extern Row D_8014F7B4[];

s8 *func_80141A78_ovl3(s32 arg0, s8 *arg1) {
    return arg1 + D_8014F7B4[arg0].unk0 * 3;
}

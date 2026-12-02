#include "common.h"

typedef struct Entry { char pad0[0xC]; } Entry;             /* 0xC */
typedef struct S800A9478 {
    char pad0[0x12C];
    Entry unk12C[50];
} S800A9478;
typedef struct S800BD930 {
    char pad0[0x18];
    s32 unk18;
} S800BD930;

extern S800A9478 D_800A9478;
extern S800BD930 D_800BD930;
extern s32 D_8015B9E4;

void func_80109238_ovl3(Entry *);
void func_8010ABD8_ovl3(s32, s32, s32);

void func_80109264_ovl3(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        func_8010ABD8_ovl3(i, -1, -1);
        func_80109238_ovl3(&D_800A9478.unk12C[i]);
    }
    D_800BD930.unk18 = 0;
    D_8015B9E4 = 0;
}

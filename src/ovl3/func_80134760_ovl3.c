#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 pad3[9];
} Entry;

typedef struct {
    u8 pad0[0x128];
    Entry unk128[0x32];
} Unk800A9478;

typedef struct {
    u8 pad0[0x70];
#ifdef TARGET_PC
    /* PC: one for each of the four wrestlers; the N64 text's [1] is indexed past its end, which a sanitizer stops */
    s32 unk70[4];
#else
    s32 unk70[1];
#endif
} Unk800A5FB8;

extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern Unk800A5FB8 D_800A5FB8;
extern Unk800A9478 D_800A9478;

void func_80134760_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    Entry *e = &D_800A9478.unk128[arg1];

    D_800A4038[arg0] = e->unk0;
    D_800A8958[arg0] = e->unk2 & 3;
    D_800A5FB8.unk70[arg0] = arg2;
}

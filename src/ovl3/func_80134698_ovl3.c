#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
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

typedef struct {
    u8 pad0[0xF8];
#ifdef TARGET_PC
    /* PC: RunRecord's four RunWrestlerState rows (port_decls.h); the N64 text's [1] is indexed past its end */
    u8 unkF8[4][8];
#else
    u8 unkF8[1][8];
#endif
} Unk80097EC0;

extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern Unk800A5FB8 D_800A5FB8;
extern Unk800A9478 D_800A9478;
extern Unk80097EC0 D_80097EC0;
void bcopy(void *, void *, s32);

void func_80134698_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    Entry *e = &D_800A9478.unk128[arg1];

    D_800A4038[arg0] = e->unk0;
    D_800A5FB8.unk70[arg0] = e->unk3;
    D_800A8958[arg0] = e->unk2;
    if (arg2 != 0) {
        bcopy(e->unk4, D_80097EC0.unkF8[arg0], 8);
    }
}

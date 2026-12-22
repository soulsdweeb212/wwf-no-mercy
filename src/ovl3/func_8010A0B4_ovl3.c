#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[6];
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: the rows of D_800A84F8 are port_decls.h's SaveEntry. */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[4];
} S800A84F0;

void func_80109FF4_ovl3(Res *, s32);
#ifdef TARGET_PC /* PC: D_800A84F0 is 8 bytes, before the rows D_800A84F8 (port_decls.h) */
extern SaveEntry D_800A84F0;
#else
extern S800A84F0 D_800A84F0;
#endif

s32 func_8010A0B4_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;

    if (arg0 == arg1) {
        return 4;
    }
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= D_800A9478.unk112 || arg1 < 0) {
        return 0;
    }
    if (arg1 >= D_800A9478.unk112) {
        return 0;
    }
    n = -1;
    if (arg1 < arg0) {
        if (arg2 == 1) {
            arg2 = 2;
        } else if (arg2 == 2) {
            arg2 = 1;
        }
    }
#ifdef TARGET_PC
/* PC: the N64 hands func_80109FF4_ovl3 row n of D_800A84F8 (asm: D_800A84F0 + 8 + 8n). n is -1, the 8 bytes before
 * the rows, D_800A84F0 itself, and it writes a row's fields there; the PC does the same to D_800A84F0. */
    Res *row = n < 0 ? &D_800A84F0 : &D_800A84F8[n];

    func_80109FF4_ovl3(row, arg2);
#else
    func_80109FF4_ovl3(&D_800A84F0.unk8[n], arg2);
#endif
    return arg2;
}

#include "common.h"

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
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[4];
} S800A84F0;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} S800A10E4;

#ifdef TARGET_PC /* PC: D_800A84F0 is 8 bytes; its +0x8 is D_800A84F8 (port_decls.h) */
extern SaveEntry D_800A84F8[16];
#else
extern S800A84F0 D_800A84F0;
#endif
extern S800A10E4 D_800A10E4;
extern s32 D_80158344;
void func_80109FF4_ovl3(Res *, s32);
s32 func_8010F558_ovl3(s32);
void func_8010F688_ovl3(s32, s32);

s32 func_8010F6CC_ovl3(Res *arg0) {
    s32 r = -1;
    s32 side;

    if (D_800A10E4.unk24 == 3) {
        if (func_8010F558_ovl3(0) != 0) {
            D_800A10E4.unk24 = 1;
        }
    } else if (D_800A10E4.unk24 == 2) {
        if (func_8010F558_ovl3(0) != 0) {
            side = (D_80158344 != 4) ? D_80158344 : 0;
            if (side == 3) {
                arg0[1].unk6 = arg0[0].unk6 + 1;
                arg0[1].unk7 = arg0[0].unk7 + 1;
            } else if (side == 1) {
                arg0[1].unk6 = arg0[0].unk6;
                arg0[1].unk7 = arg0[0].unk7 + 1;
            } else {
                arg0[1].unk6 = arg0[0].unk6 + 1;
                arg0[1].unk7 = arg0[0].unk7;
            }
            if (arg0[1].unk6 >= D_800A10E4.unk1C) {
                if (arg0[1].unk7 >= D_800A10E4.unk18 + 5) {
                    r = 2;
                } else {
                    r = 1;
                }
            } else if (arg0[1].unk7 >= D_800A10E4.unk18 + 5) {
                r = 0;
            } else {
                D_800A10E4.unk28 = 1;
                D_800A10E4.unk2C = 1;
                D_800A10E4.unk24 = 3;
                D_800A10E4.unk30++;
            }
        }
    } else if (D_800A10E4.unk28 == 0) {
        side = (D_80158344 != 4) ? D_80158344 : 0;
        if (side != 0) {
#ifdef TARGET_PC /* PC: D_800A84F8, as above */
            func_80109FF4_ovl3(&D_800A84F8[D_800A10E4.unk30], side);
#else
            func_80109FF4_ovl3(&D_800A84F0.unk8[D_800A10E4.unk30], side);
#endif
            D_800A10E4.unk28 = 1;
            D_800A10E4.unk2C = 1;
            D_800A10E4.unk24 = 2;
#ifdef TARGET_PC /* PC: D_800A84F8, as above */
            func_8010F688_ovl3(D_800A84F8[D_800A10E4.unk30].unk6, 0);
            func_8010F688_ovl3(D_800A84F8[D_800A10E4.unk30].unk7, 1);
#else
            func_8010F688_ovl3(D_800A84F0.unk8[D_800A10E4.unk30].unk6, 0);
            func_8010F688_ovl3(D_800A84F0.unk8[D_800A10E4.unk30].unk7, 1);
#endif
        }
    }
    return r;
}

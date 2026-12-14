#include "common.h"

typedef struct { s32 a, b, c; } V12;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4(s32);
#endif
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
extern s32 D_80097EC0;
extern V12 D_8014D1A8[];
extern f64 D_8014F070;
extern f64 D_8014F0A0;
extern u8 *D_80159618;
extern u8 *D_8015A6F0;
extern u8 D_80162A80;
extern s32 D_8016B594;
extern u8 *D_8016B8E8;
extern u8 *D_8016B92C;
extern u8 D_8016B9C0[];
#ifdef TARGET_PC
/* PC: D_8016B9C8 is inside the object at D_8016B9C0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_8016B9C8 (*(f32 *)(D_8016B9C0 + 0x8))
#else
extern f32 D_8016B9C8;
#endif
#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

s32 func_800F6524(void) {
    f32 r;
    u8 *p;

    if (F(D_8016B8E8, u16, 0x82) & 4) {
        func_800FCEB4(0);
        return 0;
    }
    if (F(D_8016B8E8, u8, 0xE9) & 0x10 && (F(D_80159618, u16, 0x82) & 4) && (D_80162A80 & 1)) {
        if (D_8016B594 < 4) return 0;
    }
    if (D_8016B9C8 > D_8014F070) return 0;
    if (D_80097EC0 & 0x2000) {
        switch (F(D_8016B92C, s32, 0x14)) {
        case 66: case 68: case 70: case 72: case 74:
            return 0;
        case 67: case 69: case 71: case 73:
            break;
        }
    }
    r = func_8012EA74(D_8016B9C0, &D_8014D1A8[F(D_8015A6F0, s16, 0x52)]);
    p = D_8015A6F0;
    if (!(r < (f64)F(SLOT_PTR(u8, F(p, SLOT_OF(u8), 0x8C)), f32, 0x58) + D_8014F0A0)) return 0;
    if (F(p, s16, 0x50) >= 0x3D || func_8012E040(0x64)) {
        func_800FCEB4(0x41);
        return 1;
    }
    return 0;
}

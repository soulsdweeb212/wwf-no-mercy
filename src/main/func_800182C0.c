#include "common.h"

/* identical to func_8000E6AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u16 D_8006A2A4[];
extern u8 D_80031060[];
extern s16 D_80030DD4[];

/* Resolves the sound id for anim arg0 / channel arg1 through the two-level
 * D_8006A2A4 / D_80031060 / D_80030DD4 tables. */
s16 func_8000E4FC(s16 arg0, s16 arg1);

extern u8 D_8006A2A0[];
extern u8 D_800706A0[];
extern u8 D_80076568[];
#ifdef TARGET_PC
/* PC: these names are inside the object at D_80076568. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_80076569 (D_80076568 + 0x1)
#define D_8007656A (D_80076568 + 0x2)
#define D_8007656B (D_80076568 + 0x3)
#else
extern u8 D_80076569[];
extern u8 D_8007656A[];
extern u8 D_8007656B[];
#endif

/* Clears the four per-entity sound descriptor/slot bytes and their enable
 * flags. */
void func_8000E644(void);

void func_80005D64(s16);

/* Clears the four per-entity sound descriptor bytes and reloads each entity's
 * descriptor. */
void func_800182C0(void) {
    s32 i;
    u32 j;

    for (i = 0, j = 0; i < 4U; i++, j += 4) {
        D_80076568[j] = 0;
        D_80076569[j] = 0;
        D_8007656A[j] = 0;
        D_8007656B[j] = 0;
        func_80005D64(i);
    }
}

extern u16 D_800306A0[];
s32 func_800032A4(s32, s32, s32, s32, s32);
void func_80013F7C(s32, s32);

/* Plays sound arg0 (remapped through D_800306A0 for ids 0x401..0x42B) if it is
 * in range, and returns the voice handle. */

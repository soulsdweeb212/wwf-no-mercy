#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. D_8015934C and D_80159342 are no variables of their own:
 * +0x14 and +0xA (stored into, so its u16 gives the N64's bytes) of screen 13 of D_80158360. */
typedef MenuEntry Part;
#define D_8015934C (D_80158360[13].unk14)
#define D_80159342 (D_80158360[13].unkA)
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;

extern Part *D_8015934C;
extern s16 D_80159342;
#endif

s32 func_8013C80C_ovl3(void);
void func_8013C30C_ovl3(s32);

s32 func_8013C91C_ovl3(s32 arg0) {
    Part *p = D_8015934C;
    s32 r = func_8013C80C_ovl3();

    p[6].unk4A |= 1;
    p[7].unk4A |= 1;
    p[9].unk4A |= 1;
    func_8013C30C_ovl3(arg0);
    D_80159342 = arg0;
    return r;
}

#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. D_8015ABAC is no variable of its own: it is the entries
 * (+0x14) of screen 33 of D_80158360. */
typedef MenuEntry Part;
#define D_8015ABAC (D_80158360[33].unk14)
#else
typedef struct Part {
    char pad0[0x529];
    u8 unk529;
} Part;

extern Part *D_8015ABAC;
#endif

void func_80141D0C_ovl3(s32, s32);

void func_80141EA4_ovl3(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the N64 reads byte +0x529 of the entries (lbu): the low byte of entry 9's u16 at +0x60. */
    func_80141D0C_ovl3(D_8015ABAC[9].unk60 & 0xFF, arg0);
#else
    func_80141D0C_ovl3(D_8015ABAC->unk529, arg0);
#endif
}

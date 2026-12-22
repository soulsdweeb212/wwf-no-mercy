#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x15];
    u8 unk61;
    u16 unk62;
    u8 pad64[0x24];
} Part;
#endif

void func_80141D0C_ovl3(s32, s32);
void func_80141D50_ovl3(s32, s32, u8 *);
#ifdef TARGET_PC
/* PC: D_8015ABAC is no variable of its own: it is the entries (+0x14) of screen 33 of D_80158360. */
#define D_8015ABAC (D_80158360[33].unk14)
#else
extern Part *D_8015ABAC;
#endif
extern s8 D_80105A00[];
extern u8 D_801064E0[];

void func_80142404_ovl3(s32 arg0, s32 arg1) {
    Part *p = D_8015ABAC;
    Part *from = NULL;
    Part *to = NULL;
    s32 i;

    for (i = 0; i < 9; i++, p++) {
        if (p->unk4A & 0xF) {
            break;
        }
#ifdef TARGET_PC
        /* PC: the N64 reads byte +0x61 (lbu): the low byte of the entry's u16 at +0x60. */
        if ((p->unk60 & 0xFF) == arg0) {
            to = p;
        }
        if ((p->unk60 & 0xFF) == arg1) {
            from = p;
        }
#else
        if (p->unk61 == arg0) {
            to = p;
        }
        if (p->unk61 == arg1) {
            from = p;
        }
#endif
    }
    if (to != NULL && from != NULL) {
        to->unk62 = from->unk62;
        D_80105A00[arg0] = D_80105A00[arg1];
        D_801064E0[arg0 * 2] = D_801064E0[arg1 * 2];
        D_801064E0[arg0 * 2 + 1] = D_801064E0[arg1 * 2 + 1];
        func_80141D0C_ovl3(arg0, D_80105A00[arg0]);
        func_80141D50_ovl3(arg0, 3, &D_801064E0[arg0 * 2]);
    }
}

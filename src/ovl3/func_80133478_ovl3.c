#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    s16 unk50;
    u8 pad52[0x56 - 0x52];
    u8 unk56;
    u8 pad57[0x5A - 0x57];
    u16 unk5A;
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0x88 - 0x7C];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA - 6];
    u16 unkA;
    u8 padC[0x14 - 0xC];
    Part *unk14;
    u8 pad18[0x138 - 0x18];
} Menu;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern u16 D_80104D08[];
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8010791C_ovl3(Part *, s32);

void func_80133478_ovl3(s32 arg0) {
    Menu *m = &D_80158360[arg0];
    Part *p = &m->unk14[m->unk4];
    s32 n;
    s32 i;

    switch (arg0) {
    case 0x15:
        n = 14;
        break;
    case 0x23:
        n = 23;
        break;
    case 0x11:
        n = 10;
        break;
    case 0x13:
        n = 5;
        break;
    case 0x20:
        if (p->unk60 == 0x510A) {
            n = 9;
        } else {
            n = 11;
        }
        break;
    default:
        return;
    }
    if (p->unk62 == 0) {
        D_80104D08[0] = p->unk4C;
        p->unk62 = 1;
        p->unk44 = -36.0f;
        if (arg0 != 0x20 || p->unk60 != 0x510A) {
            p->unk5C = 0x500;
            p->unk40 = -48.0f;
        }
        func_8012D2A0_ovl3(p, 1, 0x10, 0xE0);
        func_8010791C_ovl3(p, -2);
        for (i = 0; i < n; i++) {
            if (i != m->unk4) {
                m->unk14[i].unk4A |= 2;
                func_8010791C_ovl3(&m->unk14[i], 0);
            }
        }
    } else {
        p->unk62 = 2;
        func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
        func_8010791C_ovl3(p, 0);
        for (i = 0; i < n; i++) {
            m->unk14[i].unk4A &= ~2;
        }
    }
}

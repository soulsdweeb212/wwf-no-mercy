#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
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
#endif

#ifdef TARGET_PC
/* PC: D_80158FA4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158FA4 (D_80158360[10].unk14)
#else
extern Part *D_80158FA4;
#endif
#ifdef TARGET_PC
/* PC: D_8015B820 is the third and fourth numbers of D_8015B818, one object of four s32 (D_8015B824 is the fourth). */
extern s32 D_8015B818[4];
#define D_8015B820 (&D_8015B818[2])
#else
extern s32 D_8015B820[2];
#endif
extern s32 D_801581F0[4];
extern s32 D_801582A0[4];
void func_8010791C_ovl3(Part *, s32);

s32 func_801324E8_ovl3(s32 arg0, s32 arg1) {
    Part *p = &D_80158FA4[arg1 + 1];

    if (arg0 < 0) {
        p->unk5C = 0x400;
        func_8010791C_ovl3(p, 0);
        p->unk4A &= ~8;
        p->unk60 &= ~0x10;
    } else if (arg0 == 0) {
        p->unk5C = 0x500;
        func_8010791C_ovl3(p, 1);
        p->unk4A |= 8;
        p->unk60 |= 0x10;
    } else {
        p->unk5C = 0x500;
        func_8010791C_ovl3(p, -1);
        p->unk60 |= 0x10;
        D_8015B820[0] = p->unk40;
        D_8015B820[1] = p->unk44;
        p = &D_80158FA4[D_801581F0[0] + 1];
        D_801581F0[2] = p->unk40;
        D_801581F0[3] = p->unk44;
        func_8010791C_ovl3(p, -1);
        D_801582A0[0] = 12;
        D_801582A0[1] = 0;
    }
    return p->unk60 & 0xF;
}

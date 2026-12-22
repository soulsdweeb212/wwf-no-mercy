#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80159200 for a variable of its own; overlay 3's is D_80159200_ovl3 (port_decls.h). */
#define D_80159200 D_80159200_ovl3
#endif

typedef struct {
    u8 pad0[0xC];
} Item;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    Item *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    u8 pad7E[0xA];
} Part;

#ifdef TARGET_PC
/* PC: the tag that port_decls.h declares D_80159200_ovl3 with. */
typedef struct Menu_80159200 {
#else
typedef struct {
#endif
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Row;

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[0x19];
} S800A3E48;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    s8 unk0;
    u8 pad1[0x21];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

typedef struct {
    s8 unk0;
    s8 unk1;
} S8015B928;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif
void func_800E3664_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 (it returns 0, 1 or 2 in an s32) */
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif
extern u16 D_801507E0[];
extern Item D_8014BA98[];
extern Menu D_80159200;
extern Game D_800A9478;
extern S800A3E48 D_800A3E48;
extern S800BD4D0 D_800BD4D0;
extern Career D_80158170[];
extern S8015B928 *D_8015B928;
extern s8 D_80158158;

s32 func_8013B5F8_ovl3(s32 arg0) {
    Part *p;
    Team *t;
    s32 i;
    s32 n;
    s32 j;
    s32 ok;
    s32 id;
    s32 sel;
    s32 k;

    if (func_801091F0_ovl3() != 7) {
        func_800E3664_ovl1();
        p = D_80159200.unk14;
        n = 0;
        for (i = 0; i < 8; i++) {
            ok = 0;
            if (i == 0) {
                ok = 1;
            } else if (D_800A9478.unk104 & 2) {
                if (D_801507E0[i * 3] == 0x8511) {
                    ok = 1;
                }
            } else if (D_801507E0[i * 3] != 0x8511) {
                ok = 1;
            }
            if (ok) {
                p->unk4A &= 0xFFF0;
                p->unk60 = D_801507E0[i * 3];
                p->unk68 = &D_8014BA98[D_801507E0[i * 3 + 1]];
                if (D_801507E0[i * 3] == 0x850F) {
                    p->unk4A &= 0xFFF7;
                } else {
                    id = D_801507E0[i * 3 + 2];
                    if (func_800D9AB0_ovl1(8, id, 0) != 0) {
                        if (D_800A3E48.unk68[id].unk32 != 0) {
                            if (func_801091F0_ovl3() == 3 && (D_800A3E48.unk68[id].unk32 & 1)) {
                                p->unk4A &= 0xFFF7;
                            } else {
                                p->unk4A |= 8;
                            }
                        } else if (func_801091F0_ovl3() == 2) {
                            for (j = 0, t = D_800BD4D0.unkD8; j < D_80158170[0].unk2D; j++, t++) {
                                if (t->unk0 == id) {
                                    p->unk4A |= 8;
                                    break;
                                }
                            }
                            if (j == D_80158170[0].unk2D) {
                                p->unk4A &= 0xFFF7;
                            }
                        } else {
                            p->unk4A &= 0xFFF7;
                        }
                    } else {
                        p->unk4A |= 8;
                    }
                }
                p++;
                n++;
            }
        }
        for (j = n; j < 8; j++, p++) {
            p->unk4A |= 1;
            p->unk60 = 0xFFFF;
        }
        if (func_801091F0_ovl3() == 2) {
            sel = D_80158158;
        } else {
            ok = 0;
            if (D_80158158 >= 0) {
                sel = D_80158158;
                ok = 1;
            }
            if (!ok) {
                if (D_8015B928->unk1 >= 0) {
                    sel = D_8015B928->unk1;
                    ok = 1;
                }
                if (!ok) {
                    sel = -1;
                }
            }
        }
        j = 0;
        if (sel >= 0) {
            p = D_80159200.unk14;
            k = sel + 1;
            for (; j < 8; j++, p++) {
                if (p->unk60 == D_801507E0[k * 3]) {
                    break;
                }
            }
        }
        p = D_80159200.unk14;
        if (p[j].unk4A & 8) {
            D_80159200.unk4 = 0;
        } else {
            D_80159200.unk4 = j;
        }
        if (n != 0) {
            return 0xC;
        }
    }
    return arg0;
}

#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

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
    u8 pad4C[0x14];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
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
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 id;
    s32 pos;
} Cur;

extern Cur D_801582A0;
extern struct {
    s32 cols;
    s32 rows;
} D_801581F0;
#ifdef TARGET_PC
/* PC: D_8015A7F0, D_8015A7FA, D_8015A7F4 and D_8015A804 are no variables of their own: screen 30 of D_80158360, its
 * +0xA, +0x4 and +0x14. */
#define D_8015A7F0 (D_80158360[30])
#define D_8015A7FA (D_80158360[30].unkA)
#define D_8015A7F4 (D_80158360[30].unk4)
#define D_8015A804 (D_80158360[30].unk14)
/* PC: D_8010663E and D_80106640 are no variables of their own: fields of overlay 1's PadRecord D_80106638 (D_8010663E
 * +0x06 and D_80106640 +0x08). */
#define D_8010663E (D_80106638.pressed)
#define D_80106640 (D_80106638.unk8)
#else
extern Menu D_8015A7F0;
extern u16 D_8015A7FA; /* D_8015A7F0.unkA */
extern s16 D_8015A7F4; /* D_8015A7F0.unk4 */
extern Part *D_8015A804; /* D_8015A7F0.unk14 */
extern u16 D_8010663E;
extern u16 D_80106640;
#endif
extern s32 D_8015B9E0;
#ifdef TARGET_PC
/* PC: D_8010555A is no variable of its own: it is the second of the text entry's two buffers of 0x22 bytes at
 * D_80105538 (func_8013DEE4_ovl3). */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
#else
extern u8 D_8010555A[];
#endif

s32 func_8013F18C_ovl3(s32);
void func_8013E86C_ovl3(s32);
void func_8013E6C4_ovl3(void);
void func_8013E9B4_ovl3(void);
void func_8013EAD4_ovl3(void);
void func_8013EB98_ovl3(void);
void func_8013EC58_ovl3(void);
s32 func_8013ECF0_ovl3(void);
void func_8013E51C_ovl3(void);
void func_8013E924_ovl3(void);
void func_8013DDF0_ovl3(Part *);
s32 func_80113574_ovl3(s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
s32 func_8013EDB0_ovl3(u8 *);

s32 func_8013F8C4_ovl3(void) {
    Part *p = D_8015A804;
    s32 ret = 0x1E;
    Menu *m = &D_8015A7F0;
    Part *p2 = p;
    Part *q = &p2[8];
    s32 kind = q->unk60 & 0xFF;
    s32 old = D_8015A7F4;
    Part *r;

    if (D_801582A0.col == 15) {
        ret = func_8013F18C_ovl3(0x1E);
        if (D_801582A0.col < D_801581F0.cols) {
            if (D_801582A0.row >= D_801581F0.rows) {
                D_801582A0.row = D_801581F0.rows - 1;
            }
            if (D_8015A7FA == 2 && D_801582A0.row == 4) {
                D_801582A0.row = 3;
            }
        }
    } else {
        D_8015A7F0.unk4 = 8;
        if (D_80106640 & 0x800) {
            D_801582A0.row--;
            D_8015B9E0 = 0x406;
            if (D_8015A7FA == 2 && D_801582A0.row == 4) {
                D_801582A0.row = 3;
            } else if (m->unkA == 3 && D_801582A0.row == 2) {
                D_801582A0.row = 1;
            } else if (D_801582A0.row < 0) {
                D_801582A0.row = D_801581F0.rows - 1;
                if (D_801582A0.col < 5) {
                    D_801582A0.col = 15;
                    D_801582A0.row = 4;
                } else if (D_801582A0.col < 10) {
                    D_801582A0.col = 15;
                    D_801582A0.row = 5;
                } else {
                    D_801582A0.row = 5;
                }
            }
        } else if (D_80106640 & 0x400) {
            D_801582A0.row++;
            D_8015B9E0 = 0x406;
            func_8013E86C_ovl3(-1);
            if (D_8015A7FA == 2 && D_801582A0.row == 4) {
                D_801582A0.row = 5;
            } else if (m->unkA == 3 && D_801582A0.row == 2) {
                D_801582A0.row = 3;
            } else if (D_801581F0.rows < 6 && D_801582A0.row >= D_801581F0.rows) {
                D_801582A0.row = 0;
            } else if (D_801582A0.row >= 6) {
                if (D_801582A0.col < 5) {
                    D_801582A0.col = 15;
                    D_801582A0.row = 4;
                } else if (D_801582A0.col < 10) {
                    D_801582A0.col = 15;
                    D_801582A0.row = 5;
                } else {
                    D_801582A0.row = 0;
                }
            }
        } else if (D_80106640 & 0x200) {
            D_801582A0.col--;
            if (D_801582A0.col < 0) {
                D_801582A0.col = D_801581F0.cols - 1;
            }
            func_8013E86C_ovl3(-1);
            D_8015B9E0 = 0x406;
        } else if (D_80106640 & 0x100) {
            D_801582A0.col++;
            if (D_801582A0.col == D_801581F0.cols) {
                D_801582A0.col = 0;
            }
            if (D_801582A0.col > D_801581F0.cols) {
                D_801582A0.col = 0;
            }
            func_8013E86C_ovl3(1);
            D_8015B9E0 = 0x406;
        } else if (D_8010663E & 0x8000) {
            if (D_8015A7FA == 1) {
                func_8013E6C4_ovl3();
            } else if (D_8015A7FA == 2) {
                func_8013E9B4_ovl3();
            } else {
                func_8013EAD4_ovl3();
            }
            D_8015B9E0 = 0x405;
        } else if (D_8010663E & 0x4000) {
            if (p[8].unk60 & 0x40) {
                D_801582A0.col = 15;
                D_801582A0.row = 5;
                D_8015B9E0 = 0x401;
            } else {
                func_8013EB98_ovl3();
                D_8015B9E0 = 0x403;
            }
        } else if (D_8010663E & 1) {
            if (p[8].unk60 & 0x40) {
                D_801582A0.col = 15;
                D_801582A0.row = 5;
                D_8015B9E0 = 0x401;
            } else {
                func_8013EC58_ovl3();
                D_8015B9E0 = 0x405;
                if (func_8013ECF0_ovl3() != 0) {
                    D_801582A0.pos++;
                }
            }
        } else if (D_8010663E & 0x10) {
            if (D_8015A7FA == 1) {
                D_801582A0.pos++;
                if (D_801582A0.pos >= 3) {
                    D_801582A0.pos = 0;
                }
                func_8013E51C_ovl3();
                D_8015B9E0 = 0x40A;
            } else if (m->unkA == 2) {
                D_801582A0.pos ^= 1;
                func_8013E924_ovl3();
                D_8015B9E0 = 0x40A;
            } else if (func_8013ECF0_ovl3() != 0) {
                D_801582A0.pos++;
                D_8015B9E0 = 0x403;
            }
        } else if (D_8010663E & 0x20) {
            if (D_8015A7FA == 1) {
                D_801582A0.pos--;
                if (D_801582A0.pos < 0) {
                    D_801582A0.pos = 2;
                }
                func_8013E51C_ovl3();
                D_8015B9E0 = 0x40A;
            } else if (D_8015A7FA == 2) {
                D_801582A0.pos ^= 1;
                func_8013E924_ovl3();
                D_8015B9E0 = 0x40A;
            } else if (D_801582A0.pos != 0) {
                D_801582A0.pos--;
                D_8015B9E0 = 0x403;
            }
        } else if (D_8010663E & 4) {
            /* empty test: the second pointer has to be used once more for the same registers */
            if (p2[8].unk60 & 0x40) {
            }
        } else if (D_8010663E & 8) {
        } else if (D_8010663E & 2) {
        } else if (D_8010663E & 0x1000) {
            D_801582A0.col = 15;
            D_801582A0.row = 4;
            D_8015B9E0 = 0x401;
        }
        if (D_801582A0.col != D_801581F0.cols && m->unkA == 2) {
            if (D_801582A0.row == 5) {
                D_801582A0.pos = 1;
            } else {
                D_801582A0.pos = 0;
            }
        }
    }
    if (kind != (q->unk60 & 0xFF)) {
        func_8013DDF0_ovl3(q);
        if (q->unk60 & 0x80) {
            q->unk62 = func_80113574_ovl3(q->unk60 & 0x7F);
            if (q->unk62 >= D_801581F0.rows - 6) {
                D_801582A0.row = q->unk62 - (D_801581F0.rows - 6);
                q->unk62 = D_801581F0.rows - 6;
            }
        }
    }
    if (old != m->unk4) {
        func_8012D2A0_ovl3(&m->unk14[m->unk4], 6, 0x90, 0x60);
    }
    r = m->unk14;
    if (m->unkA == 0) {
        if (D_801582A0.id == 0x5114) {
            r[4].unk4A &= 0xFFFB;
            if (D_8010555A[0] != 0) {
                r[4].unk60 = 0x67F;
            } else {
                r[4].unk60 = 0x680;
            }
        } else if (func_8013EDB0_ovl3(D_8010555A) != 0) {
            r[4].unk4A &= 0xFFFB;
        } else {
            r[4].unk4A |= 4;
            if (m->unk4 == 4) {
                D_8015A7F0.unk4 = 5;
            }
        }
    }
    return ret;
}

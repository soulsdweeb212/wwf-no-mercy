#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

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
extern Menu D_8015A7F0;
extern u16 D_8015A7FA; /* D_8015A7F0.unkA */
extern s16 D_8015A7F4; /* D_8015A7F0.unk4 */
extern Part *D_8015A804; /* D_8015A7F0.unk14 */
extern u16 D_8010663E;
extern u16 D_80106640;
extern s32 D_8015B9E0;
extern u8 D_8010555A[];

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

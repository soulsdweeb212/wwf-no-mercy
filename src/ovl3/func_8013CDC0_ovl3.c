#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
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
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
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
#ifdef TARGET_PC
/* PC: D_80159338, D_8015934C and D_80159342 are no variables of their own: screen 13 of D_80158360, its +0x14 and
 * its +0xA. */
#define D_80159338 (D_80158360[13])
#define D_8015934C (D_80158360[13].unk14)
#define D_80159342 (D_80158360[13].unkA)
#else
extern Menu D_80159338;
extern Part *D_8015934C; /* D_80159338.unk14 */
extern u16 D_80159342; /* D_80159338.unkA */
#endif
extern s32 D_800A93C4; /* D_800A9358 + 0x6C */
#ifndef TARGET_PC /* on PC the file does not read D_800F612C: see the call of func_800E4514_ovl1 */
extern s32 D_800F612C;
#endif
extern s16 D_8015832C;
extern s32 D_8015B9E0;
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
extern s32 D_8015B80C;
extern s32 D_80147F28;

void func_800E4BEC_ovl1(void);
void func_800E91A0_ovl1(s32, s32);
void func_800E31C4_ovl1(s32);
#ifdef TARGET_PC
/* PC: as its definition, func_800E4514_ovl1 takes nothing. */
void func_800E4514_ovl1(void);
#else
void func_800E4514_ovl1(s32);
#endif
void func_800E37D4_ovl1(void);
void func_8013B44C_ovl3(void);
void func_8013B57C_ovl3(void);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8010791C_ovl3(Part *, s32);
void func_8010ABD8_ovl3(s32, s32, s32);
s32 func_80140A90_ovl3(s32);
s32 func_8013D5A0_ovl3(s32);
void func_8013CAE4_ovl3(s32, s32, s32);
void func_8013CC3C_ovl3(s32, s32, s32);
s32 func_8013C5B0_ovl3(s32);
s32 func_8013B478_ovl3(s32, s32);

s32 func_8013CDC0_ovl3(s32 arg0) {
    Part *p = D_8015934C;
    Menu *m = &D_80159338;
    s32 id = p[p[4].unk62].unk60;
    s32 ret = 0xD;
    Part *q;
    Cur *c;
    Part *r;
    s32 i;
    s32 n;
    s32 plain;
    s32 check;

    switch (arg0) {
    case 0x642:
        if (!(D_80159342 & 0x20)) {
            D_800A93C4 = 0;
        }
        if (D_800A93C4 != 0) {
            func_800E4BEC_ovl1();
            func_800E91A0_ovl1(D_800A93C4 | 0x200, 0);
        } else if (D_80159342 & 0x40) {
            if (D_80159342 & 1) {
                for (i = 0xA01; i < 0xA11; i++) {
                    func_800E31C4_ovl1(i);
                }
#ifdef TARGET_PC
                /* PC: func_800E4514_ovl1 is empty; the N64 hands it the address in D_800F612C, which it never reads. */
                func_800E4514_ovl1();
#else
                func_800E4514_ovl1(D_800F612C);
#endif
            } else {
                func_800E37D4_ovl1();
            }
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        D_8015B9E0 = 0x402;
        return 0x200;
    case 0x643:
        func_8013B44C_ovl3();
        func_8013B57C_ovl3();
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        D_8015B9E0 = 0x403;
        return 0x200;
    case 0x63F:
        if (!(D_80159342 & 0xF)) {
            func_8013CDC0_ovl3(7);
            break;
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        D_8015B9E0 = 0x403;
        return 0x200;
    case 6:
    case 7:
        if (D_801582A0.pos >= 0) {
            if (m->unkA & 1) {
                D_801582A0.col = D_801582A0.pos / 18;
                D_801582A0.row = D_801582A0.pos % 18;
            } else {
                D_801582A0.col = D_801582A0.pos / 7;
                D_801582A0.row = D_801582A0.pos % 7;
            }
            D_801582A0.pos = -1;
            D_8015B9E0 = 0x403;
        } else if (D_801582A0.id >= 0) {
            p[6].unk4A &= 0xFFFD;
            p[7].unk4A &= 0xFFFD;
            q = m->unk14;
            q[8].unk60 &= 0xFF7F;
            func_8012D2A0_ovl3(&q[8], 3, 0x50, 0xA0);
            q[9].unk44 = m->unk14[8].unk64->unk2;
            func_8012D2A0_ovl3(&q[9], 0, 0x30, 0xC0);
            m->unk14[4].unk4A |= 2;
            m->unk14[5].unk4A |= 2;
            D_8015B9E0 = 0x413;
            D_80159338.unk4 = D_801582A0.id + 6;
            D_801582A0.id = -1;
        } else {
            D_80159338.unk4 = p[4].unk62;
            for (i = 0; i < 3; i++, p++) {
                p->unk4A &= 0xFFF0;
            }
            for (; i < 8; i++, p++) {
                p->unk4A &= 0xFFFD;
            }
            p = m->unk14;
            p[8].unk4A |= 2;
            func_8010791C_ovl3(&p[8], 2);
            p[4].unk60 = 0x642;
            p[4].unk4A &= 0xFFFD;
            p[5].unk4A &= 0xFFFD;
            D_8015B9E0 = 0x403;
        }
        break;
    case 5:
        if (D_80159342 & 1) {
            if (id == 0x631) {
                if (D_801582A0.col != 0) {
                    i = D_801582A0.row + 0xB01;
                } else {
                    i = D_801582A0.row + 0xA01;
                }
                func_8010ABD8_ovl3(D_800BD948, i, 0);
                D_8015B80C = 4;
                D_8015B9E0 = 0x413;
                return func_80140A90_ovl3(D_800BD948++);
            }
            if (D_801582A0.pos < 0) {
                D_801582A0.pos = D_801582A0.col * 18 + D_801582A0.row;
                func_8013D5A0_ovl3(0x400);
            } else {
                func_8013CAE4_ovl3(D_801582A0.pos, D_801582A0.col * 18 + D_801582A0.row, id);
                D_801582A0.pos = -1;
            }
            D_8015B9E0 = 0x402;
        } else {
            c = &D_801582A0;
            n = c->col * 7 + c->row;
            switch (id) {
            case 0x631:
                D_8015B9E0 = 0x413;
                break;
            case 0x633:
                D_8015B9E0 = 0x413;
                break;
            default:
                if (c->pos < 0) {
                    c->pos = n;
                    func_8013D5A0_ovl3(0x400);
                } else {
                    func_8013CC3C_ovl3(c->pos, n, id);
                    c->pos = -1;
                }
                D_8015B9E0 = 0x413;
                break;
            }
        }
        break;
    case 0x636:
    case 0x637:
    case 0x638:
    case 0x639:
        p += 8;
        p->unk62 = func_8013C5B0_ovl3(arg0 - 0x636);
        p->unk60 = 0x3300;
        p->unk74 = 0;
        p->unk76 = p->unk62 - 8;
        break;
    default:
        m->unk14[4].unk62 = m->unk4;
        id = m->unk14[m->unk4].unk60;
        for (i = 0; i < 3; i++, p++) {
            p->unk4A |= 2;
        }
        D_801582A0.col = D_801582A0.row = 0;
        D_801582A0.id = D_801582A0.pos = -1;
        plain = !(m->unkA & 1);
        check = id != 0x631;
        if (plain & check) {
            D_801582A0.row = -1;
            for (i = 0; i < 7; i++) {
                if (func_8013B478_ovl3(i, 1) == 0) {
                    D_801582A0.row = i;
                    break;
                }
            }
            if (D_801582A0.row < 0) {
                D_801582A0.col = 1;
                D_801582A0.row = 0;
            }
        }
        D_80159338.unk4 = D_801582A0.col + 6;
        m->unk14[4].unk4A |= 2;
        m->unk14[5].unk4A |= 2;
        r = m->unk14;
        r[8].unk4A &= 0xFFFC;
        p = &r[8];
        if (m->unkA & 1) {
            p->unk60 = 0x3141;
        } else {
            p->unk60 = D_801582A0.col * 7 + 0x7800 + D_801582A0.row;
            m->unk14[9].unk60 = D_801582A0.col * 7 + 0x7900 + D_801582A0.row;
        }
        p->unk74 = 0;
        if (!(m->unkA & 1)) {
            D_80147F28 = -1;
        }
        break;
    }
    if ((arg0 != 7) & (ret == 0xD)) {
        if (D_8015832C > 0) {
            D_8015832C--;
        }
    }
    return ret;
}

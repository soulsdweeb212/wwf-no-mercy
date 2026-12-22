#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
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
    u8 pad10[2];
    s16 unk12;
    u16 unk14;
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
    u8 pad52[4];
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
    s16 unk74[2];
    s16 unk78[2];
    u8 pad7C[0xC];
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
    u8 pad0[0x104];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Game;

#ifdef TARGET_PC
/* PC: the rows are port_decls.h's SaveEntry (D_800A84F8). */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[0x46];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Bracket;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Bracket D_800A10E4;
#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
extern s32 D_8015B9E0;
extern s16 D_800457A4;
extern u16 D_80106646[];
extern s32 D_801581F0[4];
extern s32 D_8015B818[2];
extern s32 D_801582A0[4];

void func_8010B5D4_ovl3(s32, s32);
s32 func_8013105C_ovl3(s32);
s32 func_80131860_ovl3(s32, s32, s32, s32);
s32 func_801324E8_ovl3(s32, s32);
s32 func_801326E0_ovl3(s32);

s32 func_801318E0_ovl3(s32 arg0) {
    Menu *m = &D_80158F90;
    Part *part = &m->unk14[m->unk4];
    Part *p = m->unk14;
    s32 r = -1;
    s32 count;
    s32 dir;
    s32 low;
    s32 n;
    s32 match;
    s32 i;

    if (m->unk4 == 0x11) {
        r = 10;
        if (D_801582A0[0] != 0) {
            D_800A9478.unk118 = -1;
            D_800A9478.unk116 = -1;
        } else {
            for (i = 0; i < 2; i++) {
                arg0 = D_80106646[i];
                if (i == 0) {
                    count = D_800A9478.unk112;
                } else {
                    count = D_800A9478.unk114;
                }
#ifdef TARGET_PC
                /* PC: the N64 view reads +0x74 and +0x78 as two pairs of s16, one number of each for side i: MenuEntry's
                 * pair74 and pair78 (port_decls.h). */
                if (arg0 & 0x8000) {
                    if (part->pair74[i] == 5) {
                        part->pair74[i] = -1;
                        m->unk14[15 + i].unk4A |= 4;
                    } else if (count >= 2 && part->pair74[i] >= 0) {
                        if (part->pair78[i] < 0) {
                            s16 k = part->pair74[i];

                            part->pair78[i] = k;
                            func_801324E8_ovl3(0, k + i * 5);
                            part->pair74[i] = func_80131860_ovl3(part->pair74[i], count, part->pair78[i], 1);
                            m->unk14[15 + i].unk4A |= 4;
                        } else {
                            D_801581F0[0] = part->pair78[i] + i * 5;
                            D_8015B818[0] = part->pair74[i] + i * 5;
                            func_801324E8_ovl3(1, D_8015B818[0]);
                        }
                    }
                    D_8015B9E0 = 0x402;
                } else if (arg0 & 0x4000) {
                    D_8015B9E0 = 0x403;
                    if (part->pair74[i] == 5) {
                        r = 0x200;
                    } else if (part->pair74[i] < 0 || part->pair78[i] < 0) {
                        part->pair74[i] = 5;
                        D_8015B9E0 = 0x404;
                        m->unk14[15 + i].unk4A &= ~4;
                    } else {
                        func_801324E8_ovl3(-1, part->pair78[i] + i * 5);
                        part->pair74[i] = part->pair78[i];
                        part->pair78[i] = -1;
                        m->unk14[15 + i].unk4A &= ~4;
                    }
                } else if (count >= 2 && part->pair74[i] >= 0) {
                    n = part->pair74[i];
                    dir = 0;
                    if (arg0 & 0x400) {
                        dir = 1;
                    } else if (arg0 & 0x800) {
                        dir = -1;
                    }
                    if (dir != 0) {
                        n = func_80131860_ovl3(n, count, part->pair78[i], dir);
                    }
                    if (n != part->pair74[i]) {
                        if (n < 0 || (n < 5 && n >= count)) {
                            n = 5;
                        }
                        if (n >= 6) {
                            n = 0;
                        }
                        part->pair74[i] = n;
                        D_8015B9E0 = 0x404;
                    }
                }
                if (D_801582A0[0] != 0) {
                    break;
                }
                if (part->pair74[i] < 0) {
                    n = -1;
                } else if (part->pair74[i] == 5) {
                    n = i + 10;
                } else {
                    n = part->pair74[i] + i * 5;
                }
#else
                if (arg0 & 0x8000) {
                    if (part->unk74[i] == 5) {
                        part->unk74[i] = -1;
                        m->unk14[15 + i].unk4A |= 4;
                    } else if (count >= 2 && part->unk74[i] >= 0) {
                        if (part->unk78[i] < 0) {
                            s16 k = part->unk74[i];

                            part->unk78[i] = k;
                            func_801324E8_ovl3(0, k + i * 5);
                            part->unk74[i] = func_80131860_ovl3(part->unk74[i], count, part->unk78[i], 1);
                            m->unk14[15 + i].unk4A |= 4;
                        } else {
                            D_801581F0[0] = part->unk78[i] + i * 5;
                            D_8015B818[0] = part->unk74[i] + i * 5;
                            func_801324E8_ovl3(1, D_8015B818[0]);
                        }
                    }
                    D_8015B9E0 = 0x402;
                } else if (arg0 & 0x4000) {
                    D_8015B9E0 = 0x403;
                    if (part->unk74[i] == 5) {
                        r = 0x200;
                    } else if (part->unk74[i] < 0 || part->unk78[i] < 0) {
                        part->unk74[i] = 5;
                        D_8015B9E0 = 0x404;
                        m->unk14[15 + i].unk4A &= ~4;
                    } else {
                        func_801324E8_ovl3(-1, part->unk78[i] + i * 5);
                        part->unk74[i] = part->unk78[i];
                        part->unk78[i] = -1;
                        m->unk14[15 + i].unk4A &= ~4;
                    }
                } else if (count >= 2 && part->unk74[i] >= 0) {
                    n = part->unk74[i];
                    dir = 0;
                    if (arg0 & 0x400) {
                        dir = 1;
                    } else if (arg0 & 0x800) {
                        dir = -1;
                    }
                    if (dir != 0) {
                        n = func_80131860_ovl3(n, count, part->unk78[i], dir);
                    }
                    if (n != part->unk74[i]) {
                        if (n < 0 || (n < 5 && n >= count)) {
                            n = 5;
                        }
                        if (n >= 6) {
                            n = 0;
                        }
                        part->unk74[i] = n;
                        D_8015B9E0 = 0x404;
                    }
                }
                if (D_801582A0[0] != 0) {
                    break;
                }
                if (part->unk74[i] < 0) {
                    n = -1;
                } else if (part->unk74[i] == 5) {
                    n = i + 10;
                } else {
                    n = part->unk74[i] + i * 5;
                }
#endif
                if (i != 0) {
                    D_800A9478.unk118 = n;
                } else {
                    D_800A9478.unk116 = n;
                }
            }
        }
#ifdef TARGET_PC
        /* PC: as above. */
        if (part->pair74[0] < 0 && part->pair74[1] < 0) {
            func_8010B5D4_ovl3(D_800457A4, m->unk4);
            m->unk14->unk62 = 1;
            r = func_801326E0_ovl3(0x642);
            part->pair74[1] = 5;
            part->pair74[0] = 5;
#else
        if (part->unk74[0] < 0 && part->unk74[1] < 0) {
            func_8010B5D4_ovl3(D_800457A4, m->unk4);
            m->unk14->unk62 = 1;
            r = func_801326E0_ovl3(0x642);
            part->unk74[1] = 5;
            part->unk74[0] = 5;
#endif
            m->unk14[15].unk4A &= ~4;
            m->unk14[16].unk4A &= ~4;
            D_8015B9E0 = 0x402;
        }
    } else if (part->unk64->unk12 == 0x44B) {
        n = m->unk4 - 1;
        if (n < 5) {
            low = 0;
            count = D_800A9478.unk112;
            p->unk62 = 0;
        } else {
            low = 5;
            count = D_800A9478.unk114 + 5;
            p->unk62 = 1;
        }
        if (arg0 & 0x800) {
            n--;
        } else if (arg0 & 0x400) {
            n++;
        }
        if (n < low || n >= count) {
            D_800A9478.unk116 = -1;
            r = 10;
            D_8015B9E0 = 0x404;
            m->unk4 = p->unk62 != 0 ? 0x16 : 0x14;
        } else if (m->unk4 != n + 1) {
            D_800A9478.unk116 = n;
            m->unk4 = n + 1;
            D_8015B9E0 = 0x404;
            r = 10;
        }
    } else if (part->unk64->unk12 == 0x44A) {
        if (part->unk60 == 0x642) {
            if (p->unk62 != 0) {
                count = D_800A9478.unk114;
            } else {
                count = D_800A9478.unk112;
            }
            if (count >= 2) {
                if (arg0 & 0x800) {
                    if (p->unk62 != 0) {
                        D_800A9478.unk116 = count + 4;
                        m->unk4 = count + 5;
                    } else {
                        D_800A9478.unk116 = count - 1;
                        m->unk4 = count;
                    }
                    D_8015B9E0 = 0x404;
                    r = 10;
                } else if (arg0 & 0x400) {
                    if (p->unk62 != 0) {
                        D_800A9478.unk116 = 5;
                        m->unk4 = 6;
                    } else {
                        D_800A9478.unk116 = 0;
                        m->unk4 = 1;
                    }
                    D_8015B9E0 = 0x404;
                    r = 10;
                }
            }
        } else {
            match = -1;
            if (arg0 & 0x800) {
                match = func_8013105C_ovl3(-1);
                r = 10;
            } else if (arg0 & 0x400) {
                match = func_8013105C_ovl3(1);
                r = 10;
            }
            if (match >= 0 && D_800A10E4.unk30 != match) {
                D_800A10E4.unk30 = match;
#ifdef TARGET_PC
                /* PC: the rows are D_800A84F8 (see above). */
                D_800A9478.unk116 = D_800A84F8[match].unk6;
                D_800A9478.unk118 = D_800A84F8[match].unk7;
#else
                D_800A9478.unk116 = D_800A84F0.unk8[match].unk6;
                D_800A9478.unk118 = D_800A84F0.unk8[match].unk7;
#endif
                D_8015B9E0 = 0x404;
            }
        }
    }
    return r;
}

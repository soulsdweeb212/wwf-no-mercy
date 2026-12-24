#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries, the entries' definitions and their looks (the rows of D_8014BA98) are
 * port_decls.h's MenuScreen, MenuEntry, MenuEntryDef and MenuEntryStyle, whose fields have the names of this file's
 * views but for unk60 (below). */
typedef MenuEntryDef ItemDef;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
    s16 unk10;
    u16 unk14;
} ItemDef;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Sub;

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
    union {
        u16 id;
        u8 b[2];
    } unk60;
    u16 unk62;
    ItemDef *unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    u8 padC[8];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} S800A93C8;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10CC;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} S8009ED0C;

typedef struct {
    u16 unk0;
    u16 unk2[4];
} Row;

#ifdef TARGET_PC
/* PC: D_8015B1C4 is no variable of its own: it is the entries (+0x14) of screen 38 of D_80158360; port_decls.h
 * declares D_8014BA98. */
#define D_8015B1C4 (D_80158360[38].unk14)
extern s32 D_800A872C;
extern s32 D_800A10D4;
extern s32 D_800A9418;
extern s32 D_8009ED18;
#else
extern Part *D_8015B1C4[];
extern S800A84F0 D_800A84F0;
extern S800A93C8 D_800A93C8;
extern S800A10CC D_800A10CC;
extern S8009ED0C D_8009ED0C;
extern Sub D_8014BA98[];
#endif
extern Row D_8014FB54[];
extern u16 D_801487CC[];
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8010791C_ovl3(Part *, s32);
void func_80145030_ovl3(Part *, Part *);

/* func_801450E4_ovl3 - name: openConfirmBox(entry, id, value)
 *
 * Opens a yes/no box (entry 15 of D_8015B1C4, key 0x8126) over entry, for the question id (0xF451, 0xF452: entry 14
 * copies entry and gets 0x6C9 or 0x6CA), and keeps id and value in D_800A10CC and D_800A93C8. (Inferred.)
 *
 * Terms:
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
#ifdef TARGET_PC
/* PC: an entry's +0x60 is MenuEntry's u16 unk60 (this file's union of id and b[2]; b[1], which the N64 reads with lbu
 * at +0x61, is its low byte), D_8015B1C4 the address of the entries of screen 38 (this file's array whose element 0
 * the N64 reads), and the row of D_8014BA98 comes by pointer subtraction (the N64 subtracts the two addresses as
 * u32s and divides by the row's size). The s32s at D_800A84F0 + 0x23C, D_800A10CC + 8, D_800A93C8 + 0x50 and
 * D_8009ED0C + 0xC are the variables D_800A872C, D_800A10D4, D_800A9418 and D_8009ED18 (as func_800E91A0_ovl1). */
void func_801450E4_ovl3(Part *part, s32 id, s32 arg2) {
    Part *p = D_8015B1C4;
    Part *q;
    Part *r;
    u32 n;

    D_800A872C = 0x64;
    D_800A10D4 = id;
    D_800A9418 = arg2;
    D_8009ED18 = 0;
    p[15].unk60 = 0x8126;
    p[15].unk56 = 0xFF;
    p[15].unk62 = p[16].unk60;
    p[15].unk4A &= 0xFFF0;
    q = &p[15];
    func_8012D2A0_ovl3(q, 4, 0x50, 0xA0);
    p[15].unk40 = p[16].unk40;
    p[15].unk44 = p[16].unk44;
    p[15].unk74 = p[15].unk40;
    p[15].unk76 = p[15].unk44;
    n = part->unk68 - D_8014BA98;
    p[15].unk4A &= 0xFFF0;
    func_8010791C_ovl3(q, -4);
    if (id == 0xF451) {
        Part *list = D_8015B1C4;

        func_80145030_ovl3(&list[14], part);
        list[14].unk60 = 0x6C9;
    } else if (id == 0xF452) {
        Part *list = D_8015B1C4;

        func_80145030_ovl3(&list[14], part);
        list[14].unk60 = 0x6CA;
    } else {
        switch (n) {
            case 0xC:
                q = D_8015B1C4;
                r = &q[14];
                func_80145030_ovl3(r, part);
                switch (part->unk60) {
                    case 0x622D:
                        q[14].unk60 = 0x6AB;
                        break;
                    case 0x622E:
                        q[14].unk60 = 0x6AC;
                        break;
                    case 0x622F:
                        q[14].unk60 = 0x6AD;
                        break;
                    case 0x6230:
                        q[14].unk60 = 0x6AE;
                        break;
                    default:
                        r->unk60 = D_8014FB54[part->unk60 & 0xFF].unk0;
                        break;
                }
                break;
            case 0xD:
            case 0x3C:
                func_80145030_ovl3(&D_8015B1C4[14], part);
                break;
            case 2:
                func_80145030_ovl3(&D_8015B1C4[13], part);
                break;
            case 0x17: {
                Part *list = D_8015B1C4;

                func_80145030_ovl3(&list[14], part);
                list[14].unk60 = D_801487CC[part->unk60 & 0x7F];
                break;
            }
            case 0x39: {
                Part *list = D_8015B1C4;

                func_80145030_ovl3(&list[14], part);
                list[14].unk40 = part->unk64->unk0;
                list[14].unk44 = part->unk64->unk2;
                list[14].unk60 = 0x6C6;
                break;
            }
        }
    }
}
#else
void func_801450E4_ovl3(Part *part, s32 id, s32 arg2) {
    Part *p = *D_8015B1C4;
    Part *q;
    Part *r;
    u32 n;

    D_800A84F0.unk23C = 0x64;
    D_800A10CC.unk8 = id;
    D_800A93C8.unk50 = arg2;
    D_8009ED0C.unkC = 0;
    p[15].unk60.id = 0x8126;
    p[15].unk56 = 0xFF;
    p[15].unk62 = p[16].unk60.id;
    p[15].unk4A &= 0xFFF0;
    q = &p[15];
    func_8012D2A0_ovl3(q, 4, 0x50, 0xA0);
    p[15].unk40 = p[16].unk40;
    p[15].unk44 = p[16].unk44;
    p[15].unk74 = p[15].unk40;
    p[15].unk76 = p[15].unk44;
    n = ((u32)part->unk68 - (u32)D_8014BA98) / sizeof(Sub);
    p[15].unk4A &= 0xFFF0;
    func_8010791C_ovl3(q, -4);
    if (id == 0xF451) {
        Part *list = *D_8015B1C4;

        func_80145030_ovl3(&list[14], part);
        list[14].unk60.id = 0x6C9;
    } else if (id == 0xF452) {
        Part *list = *D_8015B1C4;

        func_80145030_ovl3(&list[14], part);
        list[14].unk60.id = 0x6CA;
    } else {
        switch (n) {
            case 0xC:
                q = *D_8015B1C4;
                r = &q[14];
                func_80145030_ovl3(r, part);
                switch (part->unk60.id) {
                    case 0x622D:
                        q[14].unk60.id = 0x6AB;
                        break;
                    case 0x622E:
                        q[14].unk60.id = 0x6AC;
                        break;
                    case 0x622F:
                        q[14].unk60.id = 0x6AD;
                        break;
                    case 0x6230:
                        q[14].unk60.id = 0x6AE;
                        break;
                    default:
                        r->unk60.id = D_8014FB54[part->unk60.b[1]].unk0;
                        break;
                }
                break;
            case 0xD:
            case 0x3C:
                func_80145030_ovl3(&(*D_8015B1C4)[14], part);
                break;
            case 2:
                func_80145030_ovl3(&(*D_8015B1C4)[13], part);
                break;
            case 0x17: {
                Part *list = *D_8015B1C4;

                func_80145030_ovl3(&list[14], part);
                list[14].unk60.id = D_801487CC[part->unk60.id & 0x7F];
                break;
            }
            case 0x39: {
                Part *list = *D_8015B1C4;

                func_80145030_ovl3(&list[14], part);
                list[14].unk40 = part->unk64->unk0;
                list[14].unk44 = part->unk64->unk2;
                list[14].unk60.id = 0x6C6;
                break;
            }
        }
    }
}
#endif

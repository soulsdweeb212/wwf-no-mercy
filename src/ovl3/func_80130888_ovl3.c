#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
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
    ItemDef *unk64;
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

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x112 - 0x108];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x128 - 0x11A];
    Slot unk128[0x32];
} Unk800A9478;

extern Unk800A9478 D_800A9478;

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

#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif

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
#ifdef TARGET_PC
    /* PC: on the N64 func_80130718_ovl3 leaves the address of D_800A84F0's rows here, which no code reads; the PC
     * keeps no address in D_800A10E4. */
    s32 unk34;
#else
    void *unk34;
#endif
} Unk800A10E4;

extern Unk800A10E4 D_800A10E4;

#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
extern s32 D_800457AC;
#ifdef TARGET_PC
/* PC: D_8014BE04 is row 73 of D_8014BA98 (port_decls.h), an entry's look. */
#define D_8014BE04 (&D_8014BA98[73])
#else
extern u8 D_8014BE04[];
#endif
s32 func_8012FD8C_ovl3(void);
void func_80145620_ovl3(void);
void func_80130150_ovl3(s32);
s32 func_80130E98_ovl3(s32);
void func_80130814_ovl3(void);
s32 func_80109928_ovl3(s32);
s32 func_801099A4_ovl3(void);

s32 func_80130888_ovl3(void) {
    Menu *m = &D_80158F90;
    Part *p = m->unk14;
    Part *q;
    Part *r;
    s32 i;

    D_800457AC = 0;
    switch (D_800A10E4.unk14) {
    case 2:
        D_800A9478.unk118 = 5;
        D_800A10E4.unk30 = 0;
        D_800A9478.unk116 = 0;
#ifdef TARGET_PC
        /* PC: the rows are D_800A84F8 (see above). */
        D_800A84F8[0].unk6 = 0;
        D_800A84F8[0].unk7 = 5;
#else
        D_800A84F0.unk8[0].unk6 = 0;
        D_800A84F0.unk8[0].unk7 = 5;
#endif
        p[15].unk4A |= 1;
        m->unk14[16].unk4A |= 1;
        q = m->unk14;
        q[20].unk68 = D_8014BE04;
        q[20].unk40 = q[20].unk64->unk0;
        q[20].unk44 = q[20].unk64->unk2;
        r = m->unk14;
        r[22].unk68 = D_8014BE04;
        r[22].unk40 = r[22].unk64->unk0;
        r[22].unk44 = r[22].unk64->unk2;
        break;
    case 1:
        D_800A10E4.unk30 = func_8012FD8C_ovl3();
#ifdef TARGET_PC
        /* PC: as above. */
        D_800A9478.unk116 = D_800A84F8[D_800A10E4.unk30].unk6;
        D_800A9478.unk118 = D_800A84F8[D_800A10E4.unk30].unk7;
#else
        D_800A9478.unk116 = D_800A84F0.unk8[D_800A10E4.unk30].unk6;
        D_800A9478.unk118 = D_800A84F0.unk8[D_800A10E4.unk30].unk7;
#endif
        func_80145620_ovl3();
        break;
    default:
        func_80130150_ovl3(1);
        func_80130E98_ovl3(2);
        break;
    }
    m->unk14->unk62 = 0;
    p = &m->unk14[1];
    for (i = 0; i < 16; i++, p++) {
        if (D_800A10E4.unk14 == 0) {
            p->unk4A |= 1;
        } else {
            p->unk60 &= ~0x60;
            p->unk4A |= 8;
        }
    }
    D_80158F90.unk4 = 0x14;
    func_80130814_ovl3();
    D_800A10E4.unk24 = 1;
    if (D_800A10E4.unk14 == 0) {
        while (func_80109928_ovl3(m->unk14->unk4C) != 0) {
        }
    } else if (D_800A10E4.unk14 == 1) {
        while (func_801099A4_ovl3() != 0) {
        }
    }
    return 10;
}

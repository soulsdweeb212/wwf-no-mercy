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
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
#ifdef TARGET_PC
/* PC: D_8014BD68 is row 60 of D_8014BA98 (port_decls.h), an entry's look. */
#define D_8014BD68 (&D_8014BA98[60])
#else
extern u8 D_8014BD68[];
#endif

void func_801305D4_ovl3(void) {
    Menu *m = &D_80158F90;
    Part *p = m->unk14;

    if (D_800A9478.unk128[5].unk3 != 0) {
        Part *q;

        p += 17;
        p->unk60 = 0xFFFF;
        p->unk74 = p->unk76 = 5;
        p->unk78 = p->unk7A = -1;
        p->unk4A &= 0xFFF0;
        D_800A9478.unk116 = 10;
        D_800A9478.unk118 = 11;
        m->unk4 = 0x11;
        q = m->unk14;
        q[15].unk4A &= 0xFFF0;
        q[15].unk60 = 0x137A;
        q[15].unk40 = -78.0f;
        q[15].unk44 = 105.0f;
        q[16].unk4A &= 0xFFF0;
        q[16].unk60 = 0x137B;
        q[16].unk40 = 78.0f;
        q[16].unk44 = 105.0f;
        m->unk14[20].unk4A |= 1;
        m->unk14[22].unk4A |= 1;
    } else {
        Part *q;

        p += 20;
        p->unk68 = D_8014BD68;
        p->unk40 = -78.0f;
        p->unk44 = 105.0f;
        q = m->unk14;
        q[22].unk40 = 78.0f;
        q[22].unk44 = 105.0f;
        q[22].unk68 = D_8014BD68;
        q[22].unk4A |= 0xC;
    }
}

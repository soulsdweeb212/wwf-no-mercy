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
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Row;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Help;

#ifdef TARGET_PC
/* PC: D_80159818, D_80159A9C are places inside the screens D_80158360 (port_decls.h). */
#define D_80159818 (D_80158360[17])
#define D_80159A9C (D_80158360[19].unk14)
#else
extern Menu D_80159818;
extern Part *D_80159A9C;
#endif
extern Row D_8014FB4C[];
extern Help D_8014FF84[];
void func_80132E10_ovl3(void);
void func_80132E6C_ovl3(Part *);
s32 func_8010B63C_ovl3(s32);

void func_80132EB4_ovl3(void) {
    Menu *m = &D_80159818;
    s32 flag = 0; /* never changed: both arms of the tests below are the same call */
    Part *p;
    Part *q;
    Help *row;
    s32 i;
    u16 n;

    func_80132E10_ovl3();
    for (i = 0, p = m->unk14; i < 5; i++, p++) {
        if (flag) {
            func_80132E6C_ovl3(p);
        } else {
            func_80132E6C_ovl3(p);
        }
    }
    for (i = 0, p = D_80159A9C; i < 3; i++, p++) {
        if (flag) {
            func_80132E6C_ovl3(p);
        } else {
            func_80132E6C_ovl3(p);
        }
    }
    p = m->unk14;
    p->unk4A = (D_8014FB4C[p->unk60 & 0xFF].unk2 - 1) << 8;
    switch (func_8010B63C_ovl3(0)) {
    case 0xA:
        i = 2;
        break;
    default:
        i = 0;
        break;
    case 0x15:
        i = 4;
        break;
    case 0xF:
        i = 1;
        break;
    case 0x10:
        i = 3;
        break;
    }
    row = &D_8014FF84[i];
    q = m->unk14;
    if (row->unk0 != 0) {
        q[5].unk44 = 30.0f;
        q[6].unk44 = 45.0f;
        q[7].unk60 = row->unk0;
        q[7].unk5A = row->unk2;
        q[7].unk44 = 60.0f;
        q[7].unk4A &= 0xFFF0;
    } else {
        q[5].unk44 = 45.0f;
        q[6].unk44 = 60.0f;
        q[7].unk4A |= 1;
    }
    D_80159818.unk4 = 9;
    p = &m->unk14[8];
    n = row->unk4;
    if (n == 0x63E) {
        p[0].unk60 = 0x63F;
        p[0].unk5A = 0;
        p[0].unk44 = 97.5f;
        p[1].unk60 = row->unk4;
        p[1].unk5A = row->unk6;
        p[1].unk44 = 75.0f;
        m->unk14[8].unk4A &= 0xFFF0;
        D_80159818.unk4 = 8;
    } else {
        if (n == 0x640) {
            p[0].unk60 = row->unk4;
            p[0].unk5A = row->unk6;
            p[0].unk44 = 105.0f;
            m->unk14[8].unk4A &= 0xFFF0;
        } else {
            p[0].unk60 = 0xFFFF;
            m->unk14[8].unk4A |= 1;
        }
        p[1].unk60 = 0x63F;
        p[1].unk5A = 0;
        p[1].unk44 = 90.0f;
    }
}

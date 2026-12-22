#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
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
    u8 pad57[9];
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
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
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
    u8 pad11A[0xE];
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} Match;

extern Match D_800A8788;
#ifdef TARGET_PC
/* PC: D_801596E0 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801596E0 (D_80158360[16])
#else
extern Menu D_801596E0;
#endif
extern s16 D_800457A4;
extern s16 D_8015832C;
extern s32 D_8015B9E0;

s32 func_8012F9A8_ovl3(s32);
s32 func_8014194C_ovl3(s32);
s32 func_8012EEB4_ovl3(void);
void func_8012F910_ovl3(s32);

s32 func_8012FABC_ovl3(s32 arg0) {
    Menu *m = &D_801596E0;
    s32 r = D_800457A4;
    Part *p = &m->unk14[m->unk4];
    u16 id;
    s32 n;

    switch (arg0) {
    case -0x45C:
        D_800A9478.unk116 = -1;
        m->unkA = 0;
        func_8012F9A8_ovl3(-1);
        break;
    case 0x45C:
        if (D_800A8788.unk1C4 == 0) {
            r = func_8014194C_ovl3(0x5119);
        } else if (m->unkA == 0) {
            n = p->unk60 & 0xF;
            m->unkA = 1;
            D_800A9478.unk116 = n;
            r = 0x10;
            m->unk4 = func_8012F9A8_ovl3(D_800A9478.unk380[n]);
        } else {
            D_800A9478.unk118 = p->unk60 & 0xF;
            r = func_8012EEB4_ovl3();
        }
        break;
    case 0x45D:
        id = p->unk60;
        if (id == 0x643) {
            r = 0x200;
        } else if (D_800A8788.unk1C4 == 1) {
            r = 0x15;
        } else if (D_800A8788.unk1C4 & 0x80) {
            switch (id) {
            case 0x61A:
                if (D_800A8788.unk1C4 & 0x40) {
                    D_800A8788.unk1C4 &= ~0x80;
                    func_8012F910_ovl3(0);
                    func_8012F9A8_ovl3(-1);
                    m->unk4 = 1;
                    D_800A9478.unk116 = D_800A9478.unk118 = -1;
                    m->unkA = 0;
                } else {
                    r = func_8012EEB4_ovl3();
                    D_800A8788.unk1C4 &= ~0x80;
                }
                D_8015832C = 0;
                break;
            case 0x619:
                r = 5;
                D_800A9478.unk112 = 0x10;
                if (D_8015832C > 0) {
                    D_8015832C--;
                }
                D_8015B9E0 = 0x402;
                break;
            }
        } else {
            r = func_8012EEB4_ovl3();
        }
        break;
    }
    return r;
}

#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x5A - 0x52];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x74 - 0x64];
    u16 unk74;
    u16 unk76;
    u8 pad78[0x88 - 0x78];
} Part;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Row;

typedef struct {
    u8 pad0[8];
    s8 unk8[0x20];
} Unk80091CA0;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[4];
    u16 unkA;
    u8 padC[8];
    Part *unk14;
} Menu;

extern Menu D_80159CF8;
extern Row D_8014FB4C[];
extern Unk80091CA0 D_80091CA0;
void func_80133FD8_ovl3(s32);
s32 func_80133988_ovl3(s32);
s32 func_80133ABC_ovl3(void);

void func_80133FE0_ovl3(void) {
    Menu *m = &D_80159CF8;
    Part *p = m->unk14;
    s32 i;
    s32 n;

    for (i = 0; i < m->unkA; i++, p++) {
        n = D_8014FB4C[p->unk60 & 0xFF].unk4;
        if (D_80091CA0.unk8[n] != p->unk4E) {
            D_80091CA0.unk8[n] = p->unk4E;
            if (p->unk62 == 0) {
                func_80133FD8_ovl3(n);
                m->unkA = func_80133988_ovl3(-1);
            }
            break;
        }
    }
    func_80133ABC_ovl3();
}

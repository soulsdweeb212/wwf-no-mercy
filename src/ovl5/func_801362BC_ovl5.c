#include "common.h"

typedef struct {
    u16 id[4];
    u16 unk8;
} Set;

typedef struct {
    u16 unk0;
    u16 unk2[8];
    u16 unk12;
    Set unk14[10];
} Ids;

typedef struct {
    s16 id;
    u8 pad2[0xA];
} Ent;

typedef struct {
    u8 pad0[0x100];
    u8 unk100;
    u8 pad101[0x11];
    s16 unk112;
    u8 pad114[0x14];
    Ent unk128[12];
} S800A9478;

typedef struct {
    s16 id[4];
    u8 pad8[0x1A];
} Team;

typedef struct {
    u8 pad0[0xDA];
    Team unkDA[10];
} S800BD4D0;

Ids *func_800E3934_ovl1(void);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
extern S800A9478 D_800A9478;
extern S800BD4D0 D_800BD4D0;
extern u8 D_801507D2;

u8 func_801362BC_ovl5(s32 id) {
    Ids *p = func_800E3934_ovl1();
    u8 used = 0;
    s32 found;
    s32 i, j, n;

    if (p->unk0 != 0) {
        for (i = 0; i < 8; i++) {
            if ((p->unk2[i] & 0xFFF) == id) {
                used = 1;
                break;
            }
        }
        for (i = 0; i < 10 && !used; i++) {
            Set *set = &p->unk14[i];

            for (j = 0; j < 4; j++) {
                if ((set->id[j] & 0xFFF) == id) {
                    used = 1;
                    break;
                }
            }
        }
    }
    if (used) {
        func_801409D4_ovl5(1, 0x2C, 8, -1, 0, 0);
    } else {
        func_801409D4_ovl5(1, 0x2C, 8, 0xFF7F7F7F, 0, 0);
    }
    if (D_800A9478.unk100 & 2) {
        n = D_800A9478.unk112 * 2;
    } else {
        n = D_800A9478.unk112;
    }
    for (i = 0; i < n; i++) {
        Ent *e = &D_800A9478.unk128[i];

        if (e->id == id) {
            break;
        }
    }
    if (i < n && n != 0) {
        func_801409D4_ovl5(1, 0x2D, 8, -1, 0, 0);
        used = 1;
    } else {
        func_801409D4_ovl5(1, 0x2D, 8, 0xFF7F7F7F, 0, 0);
    }
    found = 0;
    for (i = 0; i < D_801507D2 && !found; i++) {
        for (j = 0; j < 4; j++) {
            if (*(D_800BD4D0.unkDA[i].id + j) == id) {
                found = 1;
                break;
            }
        }
    }
    if (found) {
        func_801409D4_ovl5(1, 0x2E, 8, -1, 0, 0);
        used = 1;
    } else {
        func_801409D4_ovl5(1, 0x2E, 8, 0xFF7F7F7F, 0, 0);
    }
    return used;
}

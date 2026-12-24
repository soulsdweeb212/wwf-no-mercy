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

#ifdef TARGET_PC
/* PC: the teams are the variable D_800BD5A8 (15 rows of 0x22 bytes), as overlay 3's files name it; the N64 code
 * reaches them as D_800BD4D0 + 0xD8, but D_800BD4D0 ends at +0xD0. A team's four wrestler ids follow two bytes
 * (the N64 reads D_800BD4D0 + 0xDA + 0x22 * i + 2 * j; func_800E40B8_ovl1 reads them at +0x2 too). The type has
 * another name than the N64's Team, whose ids start at its +0x0. port_decls.h declares func_800E3934_ovl1. */
typedef struct {
    u8 unk0[2];     /* N64 +0x00 */
    s16 id[4];      /* +0x02 */
    u8 padA[0x18];  /* +0x0A */
} TeamRecord;
_Static_assert(sizeof(TeamRecord) == 0x22, "TeamRecord keeps the N64's 0x22 bytes");
#else
typedef struct {
    s16 id[4];
    u8 pad8[0x1A];
} Team;

typedef struct {
    u8 pad0[0xDA];
    Team unkDA[10];
} S800BD4D0;

Ids *func_800E3934_ovl1(void);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern S800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: the teams, as above. */
extern TeamRecord D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern u8 D_801507D2;

u8 func_801362BC_ovl5(s32 id) {
    Ids *p = func_800E3934_ovl1();
    u8 used = 0;
    s32 found;
    s32 i, j, n;

#ifdef TARGET_PC
    /* PC: the block lies in the save image, which keeps the N64's byte order: func_800ECFFC_ovl1 writes its 16-bit
     * numbers with WRITE_BE16, at +0x0 to +0x13 and the codes of the rows at +0x14 (save_put_run_rows), so they are
     * read with READ_BE16. */
    u16 savedMatch = READ_BE16(&p->unk0);
    if (savedMatch != 0) {
        for (i = 0; i < 8; i++) {
            u16 code = READ_BE16(&p->unk2[i]);
            if ((code & 0xFFF) == id) {
                used = 1;
                break;
            }
        }
        for (i = 0; i < 10 && !used; i++) {
            Set *set = &p->unk14[i];

            for (j = 0; j < 4; j++) {
                u16 rowCode = READ_BE16(&set->id[j]);
                if ((rowCode & 0xFFF) == id) {
                    used = 1;
                    break;
                }
            }
        }
    }
#else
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
#endif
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
#ifdef TARGET_PC
            /* PC: D_800BD5A8, as above. */
            if (D_800BD5A8[i].id[j] == id) {
#else
            if (*(D_800BD4D0.unkDA[i].id + j) == id) {
#endif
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

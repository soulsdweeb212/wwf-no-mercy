#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry, MenuEntryDef and MenuScreen. */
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
    u8 pad48[0x19];
    u8 unk61;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u8 pad0[0x114];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x266];
    u8 unk380[0x10];
} Game;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Work;

extern Game D_800A9478;
extern Work D_800A10E4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern s32 D_80158344;
s32 func_8010F558_ovl3(s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8012F518_ovl3(s32);

s32 func_8010F900_ovl3(void) {
    s32 order[16];
    Part *parts = D_80158360[16].unk14;
    Part *p;
    s32 i;
    s32 side;
    s32 a;
    s32 b;
    s32 win = -1;
    s32 lose;

    if (D_800A10E4.unk24 == 3 && func_8010F558_ovl3(0) != 0) {
        D_800A10E4.unk24 = 1;
    } else if (D_800A10E4.unk28 == 0) {
        side = (D_80158344 != 4) ? D_80158344 : 0;
        if (side == 1) {
            a = D_800A9478.unk116;
            b = D_800A9478.unk118;
            if (D_800A9478.unk380[a] > D_800A9478.unk380[b]) {
                win = a;
                lose = b;
            }
        } else if (side == 2) {
            a = D_800A9478.unk118;
            b = D_800A9478.unk116;
            if (D_800A9478.unk380[a] > D_800A9478.unk380[b]) {
                win = a;
                lose = b;
            }
        }
        if (win >= 0) {
            for (i = 0; i < D_800A9478.unk114; i++) {
                p = &parts[i];
#ifdef TARGET_PC /* PC: the byte +0x61 that the N64 reads is the low byte of the entry's 16-bit +0x60 */
                order[p->unk60 & 0xFF] = i;
#else
                order[p->unk61] = i;
#endif
                if ((i == win) | (i == lose)) {
                    continue;
                }
                if (D_800A9478.unk380[i] >= D_800A9478.unk380[lose] && D_800A9478.unk380[i] <= D_800A9478.unk380[win] &&
                    D_800A9478.unk380[i] != 14) {
                    D_800A9478.unk380[i]++;
                }
            }
            D_800A9478.unk380[win] = D_800A9478.unk380[lose];
            D_800A9478.unk380[lose]++;
            if (D_800A9478.unk380[lose] > 10) {
                D_800A9478.unk380[lose] = 14;
            }
            func_8012F518_ovl3(0);
            for (i = 0; i < D_800A9478.unk114; i++) {
                p = &parts[i];
#ifdef TARGET_PC /* PC: the byte +0x61 that the N64 reads is the low byte of the entry's 16-bit +0x60 */
                p->unk40 = parts[order[p->unk60 & 0xFF]].unk64->unk0;
                p->unk44 = parts[order[p->unk60 & 0xFF]].unk64->unk2;
#else
                p->unk40 = parts[order[p->unk61]].unk64->unk0;
                p->unk44 = parts[order[p->unk61]].unk64->unk2;
#endif
                func_8012D2A0_ovl3(p, 5, 0x50, 0xA0);
            }
            D_800A10E4.unk28 = 1;
            D_800A10E4.unk2C = 1;
            D_800A10E4.unk24 = 3;
        }
    }
    return 0;
}

#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the screens and their entries are port_decls.h's MenuScreen and MenuEntry. D_8015B2FC is +0x14 of screen 39 of
 * D_80158360, the address of its entries, and D_8014BAD4 row 5 of the entries' looks D_8014BA98 (12 bytes a row on the
 * N64, port_decls.h's MenuEntryStyle) (docs/port.md, "Names inside other objects"). */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#define D_8015B2FC (D_80158360[39].unk14)
#define D_8014BAD4 (&D_8014BA98[5])
extern MenuEntryStyle D_8014BA98[];
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    u8 pad48[0x18];
    u16 unk60;
    u8 pad62[6];
    void *unk68;
    u8 pad6C[0x1C];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
} Menu;
#endif

typedef struct {
    s8 unk0;
    u8 unk1;
    s8 unk2[4];
    u16 unk6;
} Mark;

extern s16 D_800457A4;
extern u16 D_80158338;
#ifndef TARGET_PC /* on PC, a field of D_80158360 and a row of D_8014BA98 (above) */
extern Part *D_8015B2FC;
#endif
extern Mark D_8015B7D0[7];
#ifndef TARGET_PC /* on PC, a row of D_8014BA98 (above) */
extern s32 D_8014BAD4[];
#endif
s32 func_80036110(void);

void func_8010C71C_ovl3(Menu *arg0, s32 arg1) {
    if (D_800457A4 >= 5) {
        return;
    }
    if (D_800457A4 >= 2) {
        Part *q = D_8015B2FC;
        Part *p = &arg0->unk14[arg1];
        s32 i;
        s32 j;

        if (D_80158338 != 0) {
            Mark *mark = D_8015B7D0;

            for (i = 0; i < 7; q++, mark++, i++) {
                if (mark->unk0 == 0) {
                    q->unk60 = i + 0x8700;
                    q->unk40 = p->unk40;
                    q->unk44 = p->unk44;
                    q->unk68 = D_8014BAD4;
                    mark->unk0 = 1;
                    mark->unk1 = D_800457A4;
                    mark->unk6 = D_80158338;
                    for (j = 0; j < 4; j++) {
                        mark->unk2[j] = func_80036110() % 15 + 10;
                    }
                    return;
                }
            }
        }
    }
}

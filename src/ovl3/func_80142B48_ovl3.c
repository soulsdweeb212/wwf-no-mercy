#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x27];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;
#endif

void func_80141EA4_ovl3(s32);
void func_801425B8_ovl3(Part *);
#ifdef TARGET_PC
/* PC: the type of func_800E6E58_ovl1's definition, which returns an s32. D_8015ABAC is no variable of its own: it is
 * the entries (+0x14) of screen 33 of D_80158360. */
s32 func_800E6E58_ovl1(s32 arg0);
#define D_8015ABAC (D_80158360[33].unk14)
#else
void func_800E6E58_ovl1(s32);
extern Part *D_8015ABAC;
#endif
extern u8 D_80106268[];

/* func_80142B48_ovl3 - name: applyChosenPart()
 *
 * Shows the part chosen in entry 9 of D_8015ABAC (D_80106268 by its +0x4C and +0x74, func_80141EA4_ovl3), refreshes
 * entry 10 (func_801425B8_ovl3) and returns func_800E6E58_ovl1(0): -1 when func_800E6540_ovl1 refuses, else bit 0x80
 * of +0x308 of D_80106128's first record, menu wrestler 0 (0 or 0x80; what it means is inferred).
 *
 * Terms:
 *   entry          one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *                  hides it), +0x60 what it shows.
 *   menu wrestler  one of the 0x318-byte records at D_80106128 (overlay 1): a wrestler shown in the menus.
 *
 * Worth knowing:
 *   - The C defines it void; func_8010DAF8_ovl3 tests what its last call leaves in v0.
 */
#ifdef TARGET_PC
/* PC: returns func_800E6E58_ovl1(0)'s answer. The N64 version is declared void, and its last call leaves that answer
 * in v0, which func_8010DAF8_ovl3 tests (port_decls.h declares this function). */
s32 func_80142B48_ovl3(void) {
    Part **list = &D_8015ABAC;

    func_80141EA4_ovl3(D_80106268[(*list)[9].unk4C + (*list)[9].unk74]);
    func_801425B8_ovl3(&(*list)[10]);
    s32 answer = func_800E6E58_ovl1(0);
    return answer;
}
#else
void func_80142B48_ovl3(void) {
    Part **list = &D_8015ABAC;

    func_80141EA4_ovl3(D_80106268[(*list)[9].unk4C + (*list)[9].unk74]);
    func_801425B8_ovl3(&(*list)[10]);
    func_800E6E58_ovl1(0);
}
#endif

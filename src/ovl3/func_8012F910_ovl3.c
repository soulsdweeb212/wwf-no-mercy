#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the looks of the entries, the rows of D_8014BA98, are port_decls.h's MenuEntryStyle. */
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Sub;
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x64];
    ItemDef *unk64;
    Sub *unk68;
    u8 pad6C[0x1C];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_801596F4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801596F4 (D_80158360[16].unk14)
#else
extern Part *D_801596F4;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014BA98 */
extern Sub D_8014BA98[];
#endif

void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8012F47C_ovl3(s32);

void func_8012F910_ovl3(void) {
    Part *p = D_801596F4;
    s32 i;

    for (i = 0; i < 17; i++, p++) {
        func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
        p->unk68 = &D_8014BA98[p->unk64->unkE];
    }
    func_8012F47C_ovl3(0x80);
}

#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct { s8 unk0; s8 unk1; s8 unk2[4]; s16 unk6; } Slot;
#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry; D_8015B2FC is +0x14 of screen 39 of D_80158360, the address of its
 * entries (docs/port.md, "Names inside other objects"). The N64 writes 0 to the floats at +0x40 and +0x44 as words:
 * 0.0f has the same bits. */
typedef MenuEntry El;
#define D_8015B2FC (D_80158360[39].unk14)
#else
typedef struct { u8 pad0[0x40]; s32 unk40; s32 unk44; u8 pad48[0x18]; u16 unk60; u8 pad62[0x26]; } El;
extern El *D_8015B2FC;
#endif

void func_8010C8D4_ovl3(Slot *arg0, s32 arg1) {
    El *el = &D_8015B2FC[arg1];
    s32 i;

    el->unk60 = 0xFFFF;
    el->unk40 = 0;
    el->unk44 = 0;
    arg0->unk0 = 0;
    arg0->unk1 = 0;
    arg0->unk6 = 0;
    for (i = 0; i < 4; i++) {
        arg0->unk2[i] = 0;
    }
}

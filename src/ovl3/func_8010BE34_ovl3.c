#include "common.h"

#ifdef TARGET_PC
/* PC: the screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[6];
    u8 unk6[4]; /* next item up, down, left, right */
    u8 padA[0xC];
} ItemDef;

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;

typedef struct {
    ItemDef **unk0;
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
} Menu;
#endif

extern s16 D_80158338;
void func_8010C71C_ovl3(Menu *, s32);

s32 func_8010BE34_ovl3(Menu *m, s32 btn) {
    s32 n = m->unk4;
    ItemDef *it;

    for (;;) {
#ifdef TARGET_PC /* PC: the N64 reads the first word of the screen's definition, MenuScreenDef's unk0 */
        it = &m->unk0->unk0[n];
#else
        it = &(*m->unk0)[n];
#endif
        if (btn & 0x800) {
            n = it->unk6[0];
            D_80158338 = 0x800;
        } else if (btn & 0x400) {
            n = it->unk6[1];
            D_80158338 = 0x400;
        } else if (btn & 0x200) {
            n = it->unk6[2];
            D_80158338 = 0x200;
        } else if (btn & 0x100) {
            n = it->unk6[3];
            D_80158338 = 0x100;
        } else {
            break;
        }
        if (m->unk4 == n) {
            break;
        }
        if (!(m->unk14[n].unk4A & 0xF)) {
            func_8010C71C_ovl3(m, n);
            break;
        }
    }
    return n;
}

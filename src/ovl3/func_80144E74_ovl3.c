#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views (but for the bytes at +0x06, below). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

typedef struct {
    u8 pad0[6];
    u8 unk6;
    u8 unk7;
} ItemDef;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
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

s32 func_80133668_ovl3(Part *);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_8015AF40 is no variable of its own: it is screen 36 of D_80158360. */
#define D_8015AF40 (D_80158360[36])
/* PC: D_80106640 is no variable of its own: fields of overlay 1's PadRecord D_80106638 (D_80106640 +0x08). */
#define D_80106640 (D_80106638.unk8)
#else
extern Menu D_8015AF40;
extern u16 D_80106640;
#endif
extern s32 D_8015B9E0;

s32 func_80144E74_ovl3(void) {
    Menu *m = &D_8015AF40;
    s32 n = m->unk4;
    Part *p = m->unk14;
    s32 ret = -1;

    p += n;
    if (p->unk60 != 0x6231 && p->unk62 != 0) {
        ret = (func_80133668_ovl3(p) != 0) ? 0x24 : -1;
    } else if (D_80106640 & 0x800) {
        switch (n) {
            case 0:
            case 5:
                if (m->unkA != 0) {
#ifdef TARGET_PC
                    /* PC: MenuEntryDef keeps the bytes +0x06 to +0x09 as unk6[4]; this file's unk6 is unk6[0]. */
                    n = p->unk64->unk6[0] + 1;
#else
                    n = p->unk64->unk6 + 1;
#endif
                    D_8015B9E0 = 0x401;
                }
                break;
            case 1:
            case 6:
                m->unkA = 0;
                break;
            case 2:
            case 7:
                m->unkA = 1;
                break;
        }
    } else if (D_80106640 & 0x400) {
        switch (n) {
            case 0:
            case 5:
                if (m->unkA != 0) {
#ifdef TARGET_PC
                    /* PC: MenuEntryDef keeps the bytes +0x06 to +0x09 as unk6[4]; this file's unk7 is unk6[1]. */
                    n = p->unk64->unk6[1] + 1;
#else
                    n = p->unk64->unk7 + 1;
#endif
                    D_8015B9E0 = 0x401;
                }
                break;
            case 3:
            case 12:
                m->unkA = 0;
                break;
            case 4:
            case 13:
                m->unkA = 1;
                break;
        }
    }
    if (n != m->unk4) {
        ret = 0x24;
        m->unk4 = n;
        func_8012D2A0_ovl3(&m->unk14[n], 6, 0x90, 0x60);
    }
    return ret;
}

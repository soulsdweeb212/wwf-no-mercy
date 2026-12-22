#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry, MenuEntryDef and MenuScreen. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x64];
    ItemDef *unk64;
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
} Menu;
#endif

#ifdef TARGET_PC
/* PC: D_8010663E and D_80106640 are no variables of their own: fields of overlay 1's PadRecord D_80106638 (D_8010663E
 * +0x06 and D_80106640 +0x08). */
#define D_8010663E (D_80106638.pressed)
#define D_80106640 (D_80106638.unk8)
#else
extern u16 D_8010663E;
extern u16 D_80106640;
#endif
extern s16 D_800457A4;
extern s16 D_8015832C;
extern s16 D_8015B7C8;
extern s32 D_8015B9E0;

s32 func_8010CE74_ovl3(Menu *, s32);
s32 func_8010D44C_ovl3(Menu *, Part *);
void func_8010B5D4_ovl3(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010F0A8_ovl3 */
s32 func_8010F0A8_ovl3(s32, Menu *, Part *);
#endif
s32 func_80110788_ovl3(Menu *, s32);

s32 func_80110C20_ovl3(Menu *menu, Part *part) {
    s32 r = -1;
    s32 buttons;
    s32 old;

    if ((D_8010663E & 0x9000) && part->unk64->unk12 >= 0) {
        old = -1;
        if (D_8010663E & 0x1000) {
            r = func_8010CE74_ovl3(menu, part->unk64->unk12);
        } else {
            old = D_8015832C;
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            r = part->unk64->unk12;
        }
        r = func_8010F0A8_ovl3(r, menu, part);
        D_8015B7C8 = 1;
        if (!(D_8010663E & 0x1000) && D_8015832C != old && D_8015B9E0 < 0) {
            D_8015B9E0 = 0x402;
        }
    } else {
        buttons = D_8010663E | D_80106640;
        if (buttons & 0x4000) {
            r = func_8010D44C_ovl3(menu, part);
            if (r == 0x200 && D_8015832C > 0) {
                D_8015B9E0 = 0x403;
            }
            if (r != 0x200 && r >= 0) {
                if (r != D_800457A4) {
                    r = func_8010F0A8_ovl3(r, menu, part);
                    D_8015B7C8 = 1;
                }
            }
        } else if (part->unk64->unk12 >= 0) {
            if (buttons & 0x20) {
                r = func_80110788_ovl3(menu, 0);
            } else if (buttons & 0x10) {
                r = func_80110788_ovl3(menu, 1);
            }
        }
    }
    return r;
}

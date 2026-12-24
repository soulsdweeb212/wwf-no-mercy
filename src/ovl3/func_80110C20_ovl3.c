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

/* func_80110C20_ovl3 - name: entryButtons(menu, entry)
 *
 * Handles the buttons on menu's selected entry and returns the screen to go to, or -1 to stay. A or Start on an entry
 * with an action (its record's +0x12 at 0 or more): Start runs func_8010CE74_ovl3, A remembers the count D_8015832C and
 * calls func_8010B5D4_ovl3; either way func_8010F0A8_ovl3 turns the action into a screen. B runs func_8010D44C_ovl3
 * (inferred: back), and its answer, when it is a screen, goes through func_8010F0A8_ovl3 too. L and R step with
 * func_80110788_ovl3.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *   entry   one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *           it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - B and the triggers also count while held (D_80106640, the repeating buttons).
 *   - D_8015B9E0 gets 0x402 or 0x403 when D_8015832C changes (inferred: a sound request).
 */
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

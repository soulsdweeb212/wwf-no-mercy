#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares overlay 1's list D_800F37B0 */
extern u8 D_F37B0[];
#endif
extern char D_80145448[][8]; /* an index base: the first real index is larger */

extern char D_80154AB0[]; /* " \?\?" */
extern char D_80154AB8[]; /* "\?\?\?" */
extern char D_80154AC0[]; /* "!!!" */

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_8000A830 */
s32 func_801091F0_ovl3(void);
s32 func_8003D7C0(char *);
char *func_8000A830(s32, s32);
#else
s32 func_8003D7C0(char *);
#endif
s32 func_8000A958(s32, s32);
s32 func_8000AA80(s32, s32);
s32 func_80113D90_ovl3(s32);
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCB14_ovl1 */
void func_800DCB14_ovl1();
#endif

#ifdef TARGET_PC
/* PC: text is a MenuKey (port_decls.h): the N64 keeps either a text's address or a number in a char *, which overlay 1
 * tells apart by the sign; the PC builds each key with menu_key_text or as the number. The list's address goes into its
 * command whole (port.h). The names that func_8000A830 finds are u8 texts; func_8003D7C0 measures char texts, the same
 * bytes. */
void func_80113A30_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    MenuKey text;
    s32 flags;
    s32 n;
    s32 w;
    s32 h;

    port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call overlay 1's list D_800F37B0 */
    GW(g++, 0xFA000000, arg3 & 0xFF);
    if (func_801091F0_ovl3() == 0xC && func_8003D7C0((char *)func_8000A830(arg1, arg2)) == 0) {
        func_800DCB14_ovl1(&g, menu_key_text(D_80145448[arg1]), 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
    } else {
        u8 *name = func_8000A830(arg1, arg2);
        func_800DCB14_ovl1(&g, menu_key_text(name), 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
    }
    n = func_8000A958(arg1, arg2);
    switch (n) {
    case 0x24:
        flags = 0xC30;
        text = menu_key_text(D_80154AB0);
        break;
    case 0x25:
        flags = 0xC30;
        text = menu_key_text(D_80154AB8);
        break;
    case 0x26:
        flags = 0xC30;
        text = menu_key_text(D_80154AC0);
        break;
    case 0x27:
        n = 0x12;
    default:
        flags = 0xC30;
        text = func_80113D90_ovl3(n);
        break;
    }
    func_800DCB14_ovl1(&g, text, 0xF0, 0xBC, arg3, flags, 0x46, 0x12);
    n = func_8000AA80(arg1, arg2);
    if (n < 0x1F4) {
        text = n + 0x64;
        flags = 0x470;
    } else {
        switch (n) {
        case 0x1F4:
            flags = 0x430;
            text = menu_key_text(D_80154AB0);
            break;
        case 0x1F5:
            flags = 0x430;
            text = menu_key_text(D_80154AB8);
            break;
        case 0x1F6:
            flags = 0x430;
            text = menu_key_text(D_80154AC0);
            break;
        case 0x1F7:
            text = 0x190;
            flags = 0x470;
            break;
        }
    }
    func_800DCB14_ovl1(&g, text, 0x131, 0xBC, arg3, flags, 0x32, 0x12);
    func_800DCB14_ovl1(&g, menu_key_text("$8 $9    Type"), 0x104, 0xCD, arg3, 0x430, 0x5A, 0x12);
    func_800DCB14_ovl1(&g, arg2 + 1, 0x140, 0xCD, arg3, 0x30, 0x1E, 0x12);
    w = arg3 * 13 / 255;
    h = arg3 * 11 / 255;
    func_80114294_ovl3(&g, 0x4598, 0x140 - w, 0xCD - h, 0x140 + w, 0xCD + h, 0xFF);
    *arg0 = g;
}
#else
void func_80113A30_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    char *text;
    s32 flags;
    s32 n;
    s32 w;
    s32 h;

    GW(g++, 0xDE000000, D_F37B0);
    GW(g++, 0xFA000000, arg3 & 0xFF);
    if (func_801091F0_ovl3() == 0xC && func_8003D7C0(func_8000A830(arg1, arg2)) == 0) {
        func_800DCB14_ovl1(&g, D_80145448[arg1], 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
    } else {
        func_800DCB14_ovl1(&g, func_8000A830(arg1, arg2), 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
    }
    n = func_8000A958(arg1, arg2);
    switch (n) {
    case 0x24:
        flags = 0xC30;
        text = D_80154AB0;
        break;
    case 0x25:
        flags = 0xC30;
        text = D_80154AB8;
        break;
    case 0x26:
        flags = 0xC30;
        text = D_80154AC0;
        break;
    case 0x27:
        n = 0x12;
    default:
        flags = 0xC30;
        text = (char *)func_80113D90_ovl3(n);
        break;
    }
    func_800DCB14_ovl1(&g, text, 0xF0, 0xBC, arg3, flags, 0x46, 0x12);
    n = func_8000AA80(arg1, arg2);
    if (n < 0x1F4) {
        text = (char *)(n + 0x64);
        flags = 0x470;
    } else {
        switch (n) {
        case 0x1F4:
            flags = 0x430;
            text = D_80154AB0;
            break;
        case 0x1F5:
            flags = 0x430;
            text = D_80154AB8;
            break;
        case 0x1F6:
            flags = 0x430;
            text = D_80154AC0;
            break;
        case 0x1F7:
            text = (char *)0x190;
            flags = 0x470;
            break;
        }
    }
    func_800DCB14_ovl1(&g, text, 0x131, 0xBC, arg3, flags, 0x32, 0x12);
    func_800DCB14_ovl1(&g, "$8 $9    Type", 0x104, 0xCD, arg3, 0x430, 0x5A, 0x12);
    func_800DCB14_ovl1(&g, arg2 + 1, 0x140, 0xCD, arg3, 0x30, 0x1E, 0x12);
    w = arg3 * 13 / 255;
    h = arg3 * 11 / 255;
    func_80114294_ovl3(&g, 0x4598, 0x140 - w, 0xCD - h, 0x140 + w, 0xCD + h, 0xFF);
    *arg0 = g;
}
#endif

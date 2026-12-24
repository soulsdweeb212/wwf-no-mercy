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
#ifdef TARGET_PC
/* PC: D_80145448 is no variable. 0x80145448 lies in overlay 3's code, and the N64 reads the text at 0x80145448 + 8 * id
 * in overlay 3 as its load from the ROM left it: for the ids that func_8000AE38 gives (1 to 0xC00), code or overlay 3's
 * data from 0x80147EE0 on; for the created wrestlers' ids 0xB01 to 0xB12, data whose rows begin with a 0 byte, an empty
 * text. The PC reads the same bytes from the ROM, at the place the overlay table's row for overlay 3 (D_80052DE8: its
 * start in the ROM at [0], its load address at [2]) gives, up to OVERLAY3_TEXT_BYTES - 1 of them (inferred: nothing
 * writes those bytes while the menus run). */
#define OVERLAY3_TEXT_BYTES 0x50 /* a text cache entry's size (func_80008184), more than a name takes */
#define OVERLAY3_TEXT_BASE 0x80145448u
extern s32 D_80052DE8[9];

static u8 *overlay3_text(s32 id) {
    static u8 overlay3TextBuffer[OVERLAY3_TEXT_BYTES]; /* one place, so that the text keeps one address */
    u32 address = OVERLAY3_TEXT_BASE + (u32)id * 8;
    u32 romStart = (u32)D_80052DE8[0];
    u32 loadAddress = (u32)D_80052DE8[2];
    RomAddr source = romStart + (address - loadAddress);

    port_rom_read(overlay3TextBuffer, source, OVERLAY3_TEXT_BYTES - 1);
    overlay3TextBuffer[OVERLAY3_TEXT_BYTES - 1] = 0;
    return overlay3TextBuffer;
}
#else
extern char D_80145448[][8]; /* an index base: the first real index is larger */
#endif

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

/* func_80113A30_ovl3 - name: drawWrestlerFacts(gfx, id, costume, alpha)
 *
 * Draws the facts of wrestler id in costume at alpha: his name (func_8000A830; in game mode 0xC an empty name is
 * replaced by D_80145448[id]), a text or picture key from func_8000A958 (0x24 to 0x26 the texts D_80154AB0 to
 * D_80154AC0, else picture n + 0x3C), one from func_8000AA80 (below 0x1F4 the number key n + 0x64, 0x1F4 to 0x1F6 the
 * same texts, 0x1F7 key 0x190), the line "$8 $9    Type" with costume + 1, and picture 0x4598 scaled by alpha.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *
 * Worth knowing:
 *   - Each key goes to func_800DCB14_ovl1; the N64 keeps a text's address and a number in the same char *.
 */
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
        func_800DCB14_ovl1(&g, menu_key_text(overlay3_text(arg1)), 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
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

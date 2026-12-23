#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
} Part;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011BD90_ovl3(Gfx *, s32, s32, s32, s32);

s32 func_80129C90_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Gfx *g;

    g = *arg0;
    GW(g++, 0xE7000000, 0);
    if (arg2 & 1) {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        func_8000A3B8(&g);
    } else {
        switch (arg2 >> 1) {
        case 1:
            func_8011BD90_ovl3(g++, 0x80, 0, 0x80, arg1->unk56 / 3);
            break;
        case 2:
            func_8011BD90_ovl3(g++, 0, 0x80, 0x80, arg1->unk56 / 3);
            break;
        default:
            func_8011BD60_ovl3(g++, 0, arg1->unk56 / 3);
            break;
        }
        GW(g++, 0xFC51FEA3, 0x44FE773B);
    }
    *arg0 = g;
    return arg2;
}

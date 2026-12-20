#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xEC)];
#else
    u8 pad0[0xEC];
#endif
    s16 unkEC;
} Unk8011209C;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk8011209C, unkEC) == offsetof(ScenePicture, unkEC),
               "Unk8011209C is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

u32 func_80034AE0(u8 *);
void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0E04_ovl1 */
s32 func_800E0E04_ovl1(Gfx **, u8 *, s32);
#endif
void func_80111F74_ovl2(u8 *, s32, s32);
extern u8 D_8012E560[][0x40];
extern u8 D_8014B678[];

/* func_8011209C_ovl2 - name: drawScrollingLetters(gfx, picture)
 *
 * Draws two rows of twelve letters each (func_80111F74_ovl2 writes the letter for k into a text buffer, overlay 1
 * draws it with func_800E0E04_ovl1) on the quads whose vertices D_8012E560 holds, the rows scrolling in opposite
 * directions with +0xEC.
 *
 * Worth knowing:
 *   - The vertices go into the command by address; on the N64 func_80034AE0 (osVirtualToPhysical) gives the physical
 *     address.
 */
void func_8011209C_ovl2(Gfx **arg0, Unk8011209C *arg1) {
    Gfx *g = *arg0;
    u8 *m = D_8012E560[0];
    s32 x;
    s32 s0;
    s32 s1;
    s32 i;
    s32 j;
    u8 *buf;
    s32 k;
    s32 t;

    func_8000A3B8(&g);
    GW(g++, 0xE3000C00, 0x80000);
    GW(g++, 0xFC127E24, 0xFFFFF3F9);
    buf = D_8014B678;
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            x = 0x14D - (arg1->unkEC >> 7);
            s0 = 0x100 - ((arg1->unkEC * 2) & 0xFF);
            s1 = s0 + 0x1100;
        } else {
            x = (arg1->unkEC >> 7) + 0x13;
            s1 = (arg1->unkEC * 2) & 0xFF;
            s0 = s1 + 0x1100;
        }
        for (i = 0; i < 12; i++, x += 0x13, m += 0x40) {
            if (i < 6) {
                t = arg1->unkEC;
                k = t & 0x3F;
            } else {
                k = (arg1->unkEC + 0x20) & 0x3F;
            }
            func_80111F74_ovl2(buf, k, x);
#ifdef TARGET_PC
            /* PC: overlay 1 is asked for the text in buf by its key (menu_key_text, port_decls.h), where the N64 passes
             * buf's address; the vertices go into the command by their address (DL_ADDR), where the N64 writes the
             * physical address that func_80034AE0 (osVirtualToPhysical) gives. */
            if (func_800E0E04_ovl1(&g, menu_key_text(buf), 0x80004000) != NULL) {
                port_dl_write_addr(g++, 0x01004008, m); /* VTX: four vertices, slots 0 to 3 */
#else
            if (func_800E0E04_ovl1(&g, buf, 0x80004000) != 0) {
                GW(g++, 0x01004008, func_80034AE0(m));
#endif
                GW(g++, 0x02140000, (s0 << 16) | 0x200);
                GW(g++, 0x02140002, (s1 << 16) | 0x200);
                GW(g++, 0x02140004, s0 << 16);
                GW(g++, 0x02140006, s1 << 16);
                if (j == 0) {
                    GW(g++, 0x07040602, 0x40200);
                } else {
                    GW(g++, 0x07000206, 0x604);
                }
            }
        }
    }
    *arg0 = g;
}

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
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xE6)];
#else
    u8 pad0[0xE6];
#endif
    s16 unkE6;
} Unk80114674;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80114674, unkE6) == offsetof(ScenePicture, unkE6),
               "Unk80114674 is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108F8_ovl2 and the lists by their own addresses */
s32 func_801108F8_ovl2(Gfx **, s32);
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80114674_ovl2 - name: drawSlidingPicture(gfx, picture)
 *
 * Draws picture 0xEA in three vertical strips of the screen whose texture coordinates slide with +0xE6, each strip
 * starting when the one before has moved far enough.
 */
void func_80114674_ovl2(Gfx **arg0, Unk80114674 *arg1) {
    s32 pad[8];
    Gfx *g = *arg0;

    if (func_801108F8_ovl2(&g, 0xEA) != 0) {
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
#endif
        GW(g++, 0xFA000000, 0x80);
        GW(g++, 0xFB000000, 0);
        if (arg1->unkE6 < 0xA0) {
            GW(g++, 0x02180000, VXY(300, 0));
            GW(g++, 0x02180002, VXY(480, 0));
            GW(g++, 0x02180004, VXY(300, 240));
            GW(g++, 0x02180006, VXY(480, 240));
            GW(g++, 0x02140000, VST(arg1->unkE6 - 0x60, 0));
            GW(g++, 0x02140002, VST(arg1->unkE6 + 0x54, 0));
            GW(g++, 0x02140004, VST(arg1->unkE6 - 0x60, 64));
            GW(g++, 0x02140006, VST(arg1->unkE6 + 0x54, 64));
            GW(g++, 0x07000206, 0x604);
        }
        if (arg1->unkE6 >= 0x60 && arg1->unkE6 < 0x154) {
            GW(g++, 0x02180000, VXY(150, 0));
            GW(g++, 0x02180002, VXY(250, 0));
            GW(g++, 0x02180004, VXY(150, 240));
            GW(g++, 0x02180006, VXY(250, 240));
            GW(g++, 0x02140000, VST(arg1->unkE6 - 0x114, 0));
            GW(g++, 0x02140002, VST(arg1->unkE6 - 0x60, 0));
            GW(g++, 0x02140004, VST(arg1->unkE6 - 0x114, 64));
            GW(g++, 0x02140006, VST(arg1->unkE6 - 0x60, 64));
            GW(g++, 0x07000206, 0x604);
        }
        if (arg1->unkE6 >= 0x114) {
            GW(g++, 0x02180000, VXY(0, 0));
            GW(g++, 0x02180002, VXY(100, 0));
            GW(g++, 0x02180004, VXY(0, 240));
            GW(g++, 0x02180006, VXY(100, 240));
            GW(g++, 0x02140000, VST(arg1->unkE6 - 0x178, 0));
            GW(g++, 0x02140002, VST(arg1->unkE6 - 0x114, 0));
            GW(g++, 0x02140004, VST(arg1->unkE6 - 0x178, 64));
            GW(g++, 0x02140006, VST(arg1->unkE6 - 0x114, 64));
            GW(g++, 0x07000206, 0x604);
        }
    }
    *arg0 = g;
}

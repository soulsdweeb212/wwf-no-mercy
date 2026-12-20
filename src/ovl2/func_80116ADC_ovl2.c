#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * move; the fields this file reads have the same names and types there. */
typedef ScenePictureInfo Anim;
typedef ScenePicture Unk80116ADC;
#else
typedef struct {
    u8 pad0[0xA];
    u16 unkA;
} Anim;

typedef struct {
    u8 pad0[0xDC];
    Anim *unkDC;
    u8 padE0[6];
    s16 unkE6;
} Unk80116ADC;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

void func_800DDEA4_ovl1(Gfx **, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110CE8_ovl2 and the lists by their own addresses */
s32 func_80110CE8_ovl2(Gfx **, s32, s32, s32, s32, s32);
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80116ADC_ovl2 - name: drawPictureWipe(gfx, picture)
 *
 * Draws the screen transition that bits 8 and 9 of the picture's flags (its info record's +0x0A) name: 0x200 black bars
 * closing from top and bottom, 0x100 a wipe from the right led by picture 0xF4, 0x300 bars that close and open again
 * (white between).
 */
void func_80116ADC_ovl2(Gfx **arg0, Unk80116ADC *arg1) {
    Gfx *g = *arg0;
    s32 h;

    switch (arg1->unkDC->unkA & 0x300) {
    case 0x200:
        if (arg1->unkE6 != 0) {
            GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
            GW(g++, 0xFA000000, 0xFF);
            if (arg1->unkE6 == 0xFF) {
                func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, 0xEF);
            } else {
                func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, arg1->unkE6 * 0xF0 / 512);
                func_800DDEA4_ovl1(&g, 0, 0xEF - arg1->unkE6 * 0xF0 / 512, 0x1DF, 0xEF);
            }
        }
        break;
    case 0x100:
        if (arg1->unkE6 != 0) {
            h = 0x1E0 - arg1->unkE6 * 0x1E0 / 256;
            if (func_80110CE8_ovl2(&g, 0xF4, 0, 0, 6, 6) != 0) {
#ifdef TARGET_PC
                /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
                port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
                port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
                GW(g++, 0xDE000000, D_F3780);
                GW(g++, 0xDE000000, D_F3748);
#endif
                GW(g++, 0xFCFFFFFF, 0xFFFCF279);
                GW(g++, 0x02180000, VXY(h - 0x7F, 0));
                GW(g++, 0x02180002, VXY(h, 0));
                GW(g++, 0x02180004, VXY(h - 0x7F, 0xF0));
                GW(g++, 0x02180006, VXY(h, 0xF0));
                GW(g++, 0x02140000, 0);
                GW(g++, 0x02140002, 0x08000000);
                GW(g++, 0x02140004, 0x1E00);
                GW(g++, 0x02140006, 0x08001E00);
                GW(g++, 0x07000206, 0x604);
            }
            GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
            GW(g++, 0xFA000000, 0xFF);
            func_800DDEA4_ovl1(&g, h, 0, 0x1DF, 0xEF);
        }
        break;
    case 0x300:
        GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
        if (arg1->unkE6 >= 0x18) {
            h = 0;
        } else if (arg1->unkE6 >= 0x10) {
            h = (0x18 - arg1->unkE6) * 0x77 / 8;
        } else if (arg1->unkE6 >= 8) {
            h = 0x77;
        } else {
            h = arg1->unkE6 * 0x77 / 8;
        }
        if (h != 0) {
            GW(g++, 0xFA000000, 0xFF);
            func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, h);
            func_800DDEA4_ovl1(&g, 0, 0xEF - h, 0x1DF, 0xEF);
        }
        if (arg1->unkE6 >= 8) {
            GW(g++, 0xFA000000, 0xFFFFFFFF);
            func_800DDEA4_ovl1(&g, 0, h, 0x1DF, 0xEF - h);
        }
        break;
    }
    *arg0 = g;
}

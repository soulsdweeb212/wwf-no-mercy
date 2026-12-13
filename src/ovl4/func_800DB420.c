#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct Img {
    u8 unk0;
    u8 unk1;
    char pad2[6];
    char unk8[8];
} Img;

#define OS_K0_TO_PHYSICAL(p) ((u32)(p) - 0x80000000)

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000F3B0 */
void func_8000F3B0(Gfx **, u32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
#endif

#ifdef TARGET_PC /* on PC, the parameters are the floats: docs/port.md, "port_decls.h" */
void func_800DB420(Gfx **arg0, Img *img, void *palette, f32 arg3, f32 arg4) {
#else
void func_800DB420(Gfx **arg0, Img *img, s32 palette, s32 arg3, f32 arg4) {
#endif
    Gfx *g = *arg0;

    GW(g++, 0xFD100000, OS_K0_TO_PHYSICAL(palette));
    GW(g++, 0xE8000000, 0);
    GW(g++, 0xF5000100, 0x07000000);
    GW(g++, 0xE6000000, 0);
    GW(g++, 0xF0000000, 0x0703C000);
    GW(g++, 0xE7000000, 0);
    func_8000F3B0(&g, OS_K0_TO_PHYSICAL(img->unk8), 2, 0, img->unk0 + 1, img->unk1 + 1, 0x80, 0x10, 0, 0, img->unk0, img->unk1 + 1, arg3, arg4);
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}

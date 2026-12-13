#include "common.h"

extern void func_8000CA18(void *, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010800 */
extern void func_80010800(s32, s32);
#endif
extern void func_800DC5A8(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DC52C */
extern s32 func_800DC52C(void *);
#endif
#ifdef TARGET_PC
/* PC: arg0 is a model part (port.h's ModelPart); the function replaces the first three commands of its material list,
 * which are port.h's 16-byte Gfx. */
void func_800DC75C(void *arg0, void *arg1) {
    ModelPart *part = arg0;
    Gfx *g;
    s32 c;
    u16 a = *(u16 *)((s8 *)arg1 + 4);
    func_8000CA18(arg0, a + 1, a);
    c = func_800DC52C(arg0);
    func_800DC5A8(arg0, arg1);
    func_80010800(part->pal, c & 0xFF);
    g = part->dl;
    { Gfx *_g = g++; _g->w0 = 0xE200001C; _g->w1 = 0x504240; }
    { Gfx *_g = g++; _g->w0 = 0xFC121824; _g->w1 = 0xFF33FFFF; }
    { Gfx *_g = g++; _g->w0 = 0xE3000A01; _g->w1 = 0; }
}
#else
typedef struct { u32 a; u32 b; } G;

void func_800DC75C(void *arg0, void *arg1) {
    G *g;
    G *h;
    s32 c;
    u16 a = *(u16 *)((s8 *)arg1 + 4);
    func_8000CA18(arg0, a + 1, a);
    c = func_800DC52C(arg0);
    func_800DC5A8(arg0, arg1);
    func_80010800(*(s32 *)((s8 *)arg0 + 0x24), c & 0xFF);
    g = *(G **)((s8 *)arg0 + 0x18);
    { G *_g = g++; _g->a = 0xE200001C; _g->b = 0x504240; }
    { G *_g = g++; _g->a = 0xFC121824; _g->b = 0xFF33FFFF; }
    { G *_g = g++; _g->a = 0xE3000A01; _g->b = 0; }
}
#endif

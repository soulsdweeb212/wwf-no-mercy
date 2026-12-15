#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx and port_decls.h declares func_800007D4 */
typedef struct { u32 w0, w1; } Gfx;
void *func_800007D4(s32);
#endif
void func_8000161C(void *);
void func_80001684(void *, s32);

/* func_8000FE4C - name: writeScreenFill(model, r, g, b, a)
 *
 * Writes a display list that covers the whole screen in one colour, used for fades (overlay 4 calls it with black
 * and with white, the alpha from D_80158F13). The list goes into a 0x300-byte block at the model's +0x10, made on the
 * first call; that call also gives the model its work block and puts it on the draw list (func_80001684,
 * func_8000161C), puts -60000.0 at +0x24 of the work block (meaning not checked) and sets +0x19 to 1.
 *
 * The list: one-cycle mode (the RDP's normal pixel mode), the colour (r, g, b, a) as the combiner's output, then 60
 * rectangles from column 0 to 479, 4 lines each. In one-cycle mode a rectangle's right edge is not painted, so column
 * 479 still shows the picture under the fade (seen at a match's start and end and before the replay). */
void func_8000FE4C(void *arg0, u8 r, u8 g, u8 b, u8 a) {
    Gfx *gp;
    Gfx *p0, *p1, *p2, *p3, *p4, *e0, *e1;
#ifndef TARGET_PC
    u32 *w;
#endif
    u32 i;
    u32 cr = r, cg = g, cb = b, ca = a;
#ifdef TARGET_PC
    /* PC: arg0 is port.h's SceneNode, whose addresses take 8 bytes each. A command has 16 bytes. */
    SceneNode *node = arg0;
    if (node->dl == NULL) {
        node->dl = func_800007D4(0x60 * sizeof(Gfx));
        func_80001684(node, 0);
        func_8000161C(node);
        node->work->unk24 = -60000.0f;
        node->unk19 = 1;
    }
    gp = node->dl;
#else
    if (*(Gfx **)((u8 *)arg0 + 0x10) == NULL) {
        *(void **)((u8 *)arg0 + 0x10) = func_800007D4(0x300);
        func_80001684(arg0, 0);
        func_8000161C(arg0);
        *(f32 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x24) = -60000.0f;
        *((u8 *)arg0 + 0x19) = 1;
    }
    gp = *(Gfx **)((u8 *)arg0 + 0x10);
#endif
    p0 = gp++;
    p1 = gp++;
    p2 = gp++;
    p3 = gp++;
    p4 = gp++;
#ifndef TARGET_PC
    w = (u32 *)gp - 1;
#endif
    p0->w0 = 0xE7000000; p0->w1 = 0;
    p1->w0 = 0xFA000000; p1->w1 = (cr << 24) | (cg << 16) | (cb << 8) | ca;
    p2->w0 = 0xE200001C; p2->w1 = 0x504240;
    p3->w0 = 0xFCFFFFFF; p3->w1 = 0xFFFDF6FB;
    p4->w0 = 0xE3000A01; p4->w1 = 0;
    i = 0;
    do {
#ifdef TARGET_PC /* on PC, a command is two words of 8 bytes: the fields, not steps of 32-bit words */
        gp->w0 = (((i + 1) << 4) & 0xFF0) | 0xF677C000;
        gp->w1 = (i << 4) & 0xFF0;
        gp++;
#else
        w += 2;
        gp++;
        w[-1] = (((i + 1) << 4) & 0xFF0) | 0xF677C000;
        w[0] = (i << 4) & 0xFF0;
#endif
        i++;
    } while (i < 0x3C);
    e0 = gp++;
    e1 = gp++;
    e0->w0 = 0xE7000000; e0->w1 = 0;
    e1->w0 = 0xDF000000; e1->w1 = 0;
}

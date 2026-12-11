#include "common.h"

#ifdef TARGET_PC
/* PC: a command is port.h's 16-byte Gfx, and the record is a model part (port.h's ModelPart), whose triangle list (gp,
 * +0x1C on N64) is a pointer at its tri field. */
typedef struct { u8 pad0; s8 count; s8 off; u8 pad3[offsetof(ModelPart, tri) - 3]; Gfx *gp; } S;
_Static_assert(offsetof(S, count) == offsetof(ModelPart, triCount) && offsetof(S, off) == offsetof(ModelPart, vtxCount) &&
                   offsetof(S, gp) == offsetof(ModelPart, tri),
               "S must follow ModelPart");
#else
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0; s8 count; s8 off; u8 pad3[0x19]; Gfx *gp; } S;
#endif
#define T(a) ((((a) * 2) & 0xFF))
#define V(a) ((((a) * 2) & 0xFF) << 8)

/* Writes the triangle list of the model part arg0 (func_8000C398.c), at its +0x1C, from its mesh p: back faces culled
 * (both cull bits cleared, then G_CULL_BACK set), one G_TRI2 for each two triangles and a G_TRI1 for an odd last one,
 * then a pipe sync and the end of the list. The triangles follow the mesh's 8-byte header and its vertices (8 bytes
 * each, count at +0x02): 3 bytes each, vertex numbers, which a command holds times 2. */
#ifdef TARGET_PC
void func_8000BEB0(void *part, u8 *p) {
    S *arg0 = part; /* PC: port_decls.h declares the record void * */
#else
void func_8000BEB0(S *arg0, u8 *p) {
#endif
    Gfx *g = arg0->gp;
    u32 i = 0;
    p += arg0->off * 8 + 8;
    { Gfx *_g = g++; _g->w0 = 0xD9FFF9FF; _g->w1 = 0; }
    { Gfx *_g = g++; _g->w0 = 0xD9FFFFFF; _g->w1 = 0x400; }
    for (; i < arg0->count - 1; i += 2) {
        Gfx *_g = g++;
        _g->w0 = (T(p[0]) << 16) | V(p[1]) | T(p[2]) | 0x06000000;
        _g->w1 = (T(p[3]) << 16) | V(p[4]) | T(p[5]);
        p += 6;
    }
    if (i < arg0->count) {
        Gfx *_g = g++;
        _g->w0 = (T(p[0]) << 16) | V(p[1]) | T(p[2]) | 0x05000000;
        _g->w1 = 0;
    }
    { Gfx *_g = g++; _g->w0 = 0xE7000000; _g->w1 = 0; }
    { Gfx *_g = g++; _g->w0 = 0xDF000000; _g->w1 = 0; }
}

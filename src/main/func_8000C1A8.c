#include "common.h"

/* An RSP vertex: the last four bytes are a colour, or a normal and alpha. */
typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    union {
        u8 c[4];
        s8 n[4];
    } u;
} Vertex;

/* A packed vertex: 8 bit s and t and a colour, or 16 bit s and t. */
typedef union {
    struct {
        s8 x, y, z;
        u8 s, t;
        u8 r, g, b;
    } c;
    struct {
        s8 x, y, z;
        u8 pad;
        u16 s, t;
    } w;
} Packed;

/* What stands before the packed vertices. */
typedef struct {
    u8 scale; /* scale - 1; bit 7: 16 bit s and t, no colour */
    u8 count; /* the low 7 bits */
    u8 unk2;
    u8 unk3;
    s8 x, y, z;
    u8 st;
} Header;

/* Unpacks a model's vertices. Revenge's func_8000486C does the same without
 * the bit 7 form. */
#ifdef TARGET_PC
void func_8000C1A8(void *outp, void *mesh) {
    Vertex *out = outp; /* PC: port_decls.h declares both parameters void * */
    Header *src = mesh;
#else
void func_8000C1A8(Vertex *out, Header *src) {
#endif
    Packed *p;
    u32 i;
    u32 n;
    s16 s, t;
    s32 scale;
    s32 wide;
    s16 x, y, z;
    Vertex *v;

    p = (Packed *)(src + 1);
    n = src->count & ~0x80;
    wide = src->scale & 0x80;
    scale = (src->scale & ~0x80) + 1;
    x = src->x << 4;
    y = src->y << 4;
    z = src->z << 4;
    s = src->st & 0xF0;
    t = (src->st << 4) & 0xF0;
    v = out;
    for (i = 0; i < n; i++) {
        v->x = (p->c.x + x) * scale;
        v->y = (p->c.y + y) * scale;
        v->z = (p->c.z + z) * scale;
        v->flag = 0;
        if (!wide) {
            v->s = ((p->c.s + s) << 5) + 8;
            v->t = ((p->c.t + t) << 5) + 8;
            v->u.c[0] = p->c.r;
            v->u.c[1] = p->c.g;
            v->u.c[2] = p->c.b;
        } else {
#ifdef TARGET_PC
            /* PC: the mesh stays in the N64's byte order, so its 16-bit s and t are read big-endian. The vertex
             * itself is in the PC's order, as LibUltraShip's renderer reads it. */
            v->s = (READ_BE16(&p->w.s) << 5) + 8;
            v->t = (READ_BE16(&p->w.t) << 5) + 8;
#else
            v->s = (p->w.s << 5) + 8;
            v->t = (p->w.t << 5) + 8;
#endif
            v->u.n[0] = -56;
            v->u.n[1] = -56;
            v->u.n[2] = -56;
        }
        v->u.c[3] = 255;
        p++;
        v++;
    }
}

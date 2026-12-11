#include "common.h"

#ifdef TARGET_PC
/* PC: part is a model part (port.h's ModelPart), whose four addresses are pointers, and a command is port.h's 16-byte
 * Gfx. The one heap block holds a1 vertices of 16 bytes (the same size as on N64), then a3 commands of material list,
 * then the triangle list's a2 / 2 + 5 commands, as on N64, where a command is 8 bytes. */
void func_8000C314(void *part, s16 a1, s16 a2, s16 a3) {
    ModelPart *p = part;
    s32 t = a1 << 4;
    u8 *v = func_800007D4(t + (a2 / 2 + 5 + a3) * (s32)sizeof(Gfx));

    p->block = v;
    p->vtx = v;
    v += t;
    p->dl = (Gfx *)v;
    p->tri = p->dl + a3;
}
#else
s32 func_800007D4();

/* Gives the model part p (func_8000C398.c) one heap block for a1 vertices, a3 commands of material list and a2
 * triangles, and points the part at its pieces: the block (+0x10), the vertices, 16 bytes each, at its start (+0x14),
 * the material list after them (+0x18), and the triangle list, a2 / 2 + 5 commands of 8 bytes, at the end (+0x1C). */
void func_8000C314(s32 *p, s16 a1, s16 a2, s16 a3) {
    s32 t = a1 << 4;
    s32 v = func_800007D4(t + (a2 / 2 + 5 + a3) * 8);
    p[4] = v;
    p[5] = v;
    v += t;
    p[6] = v;
    p[7] = v + a3 * 8;
}
#endif

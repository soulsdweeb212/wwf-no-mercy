#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u8 cn[4];
} Vtx;

typedef union {
    s32 w;
    u8 b[4];
} Color;

extern Color D_800F3B20[];

/* func_800DE8F8_ovl1 - name: colourFourVertices(vertices, colour)
 *
 * Gives the four vertices at `vertices` the colour number `colour` of the table D_800F3B20 (four bytes each: bytes
 * 1, 2 and 3 are red, green and blue): writes them into bytes 0xC to 0xE of each 16-byte vertex.
 *
 * Worth knowing:
 *   - The code reads blue as the low byte of the whole 4-byte entry (lw, then sb).
 *   - That the bytes are red, green and blue follows from where they go: a vertex's colour bytes.
 */
void func_800DE8F8_ovl1(Vtx *arg0, s32 arg1) {
    s32 pad[3];
    s32 i = 0;
    u8 r = D_800F3B20[arg1].b[1];
#ifdef TARGET_PC
    /* PC: the N64 reads the whole word and keeps its low byte, the colour's byte at +3; the table holds bytes. */
    u8 b = D_800F3B20[arg1].b[3];
#else
    s32 b = D_800F3B20[arg1].w;
#endif
    u8 g = D_800F3B20[arg1].b[2];

    do {
        arg0->cn[0] = r;
        arg0->cn[1] = g;
        arg0->cn[2] = b;
        arg0++;
        i++;
    } while (i < 4);
}
